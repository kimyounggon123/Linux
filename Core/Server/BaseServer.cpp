#include "BaseServer.hpp"


uint32_t MAX_SEND_COUNT = 60;
socklen_t ADDR_LEN = sizeof(sockaddr_in);
Resolution basicResolution = {150, 40};

bool EPOLL_DATA_REUSEPORT::Initialize(int serverSocket)
{
    if (isAlive) return true;

    // epoll 인스턴스 생성
    epfd = epoll_create(1); 

    sock = serverSocket;
        
    // 서버 소켓(Listen 소켓)을 epoll에 등록
    event.events = event_style; // 데이터 수신(접속 요청)을 관찰
    if (ET_style) event.events = event.events | EPOLLET;
    
    event.data.fd = sock;
    int ret = epoll_ctl(epfd, EPOLL_CTL_ADD, sock, &event);
    //std::cout << "ADD ret = " << ret << ", epfd = " << epfd << ", sock = " << sock << '\n';
    isAlive = true;
    return true;
}

bool BaseServer::MakeSocket(const char* bindAddr)
{
    // socket initialize
    sock = protocol == ProtocolType::UDP ? socket(domain, SOCK_DGRAM, IPPROTO_UDP) : socket(domain, SOCK_STREAM, IPPROTO_TCP);
    if (sock == -1)
    {
        std::cerr << "socket error: " << strerror(errno) << '\n';
        return false;
    }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (protocol == ProtocolType::TCP) setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt));
    
    // 서버의 포트 번호를 설정.
    memset(&addr, 0, sizeof(sockaddr_in));
    addr.sin_family = domain;
    addr.sin_port = htons(port);
    
    // 타입에 따라 허용하는 주소를 설정.
    if (privateServerFlag) 
    {
        int retval = inet_pton(domain, bindAddr, &addr.sin_addr);  // 이 서버 소켓은 bindAddr에서만 연결을 받음
        if (retval != 1) return false;
    }
    else addr.sin_addr.s_addr = htonl(INADDR_ANY); // 모든 Ipv4 인터페이스에서 연결 받음.

    // non-blocking socket setting
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    //ioctl(sock, FIONBIO, &mode);

    // socket에 주소 정보를 bind
    int ret = bind(sock, (struct sockaddr*)&addr, sizeof(addr)); // 해당 서버 주소를 사용.
    if (ret == -1) 
    {
        std::cerr << "Bind error: "
          << std::error_code(errno, std::generic_category()).message()
          << std::endl;
        return false;
    }

    if (protocol == ProtocolType::TCP && listen(sock, 5) == -1)
    {
        std::cerr << "Listen error: " << std::error_code(errno, std::generic_category()).message() << std::endl;
        return false;
    }

    return true;
}

bool BaseServer::MakeEPOLL()
{
    std::unique_ptr<EPOLL_DATA_REUSEPORT> epoll_pointer = nullptr;
    try
    {
        for (int i = 0; i < threadPoolCount; i++)
        {
            epoll_pointer = std::make_unique<EPOLL_DATA_REUSEPORT>(true);
            if (epoll_pointer == nullptr || epoll_pointer->Initialize(sock)  == false) 
            {
                throw false;
            }
            else 
            {
                //std::cout << "EPOLL " << i << " is Ready" << std::endl;    
                //sleep(1);
            }

            //dbProcessPool.AddElement(std::move(dbWorker));
            epoll_pool.push_back(std::move(epoll_pointer));
            //std::cout << "Push " << i << " is Ready" << std::endl;  
        }
    }
    catch(...)
    {
        return false;
    }
    return true;
}

bool BaseServer::Initialize(const char* serverAddr)
{
    if (!taskWorkerComponent.Initialize()) 
    {
        return false;
    }
    if (!MakeSocket(serverAddr))
    {
        return false;
    } 
    if (!MakeEPOLL()) 
    {
        return false;
    }
    if (!MakeSessionWorkers()) 
    {
        return false;
    }
    if (!MakeTaskWorkers())
    {
        return false;
    } 
    return true;
}

void BaseServer::Start()
{
    managers.Start("Manager"); 
    recverPool.Start("Recv Pool");
    senderPool.Start("Send Pool");
    broadcastPool.Start("Broadcast");
    taskWorkerComponent.Start();
}
void BaseServer::Stop() 
{
    taskWorkerComponent.Stop(); 
    recverPool.Stop("Recv Pool");
    senderPool.Stop("Send Pool");
    broadcastPool.Stop("Broadcast");
    managers.Stop("Managers");   
    epoll_pool.clear();
    if (sock != -1) 
    {
        close(sock);
        sock = -1;
    }
}

ServerAgent::ServerAgent(std::unique_ptr<BaseServer> ptr, Position resoultion): 
    isRunning(true), server(std::move(ptr)), 
    ui(resoultion, false),
    frame(60)
{}
ServerAgent::~ServerAgent() 
{
}

bool ServerAgent::Initialize(const char* bindAddr)
{   
    if (server == nullptr || !server->Initialize(bindAddr)) return false;
    if (!ui.Initialize()) return false;
    ui.InsertStatic(server->GetSessionThreadCount(), server->GetProcessThreadCount(), server->GetTaskCount(), server->GetBroadcastTaskCount());
    ui.Start();
    return true;
}

void ServerAgent::CommandAgent()
{
    MessageCode msgCode = MessageCode::CommandError;
    const std::string* command = ui.GetCommand();
    if (command == nullptr) return;

    if (*command == "exit" || *command == "quit")
    {
        msgCode = MessageCode::TryShutdown;
        isRunning = false;
    }
    else if (*command == "open")
    {
        msgCode = MessageCode::OpenGate;
        server->OpenRecvGate();
    }
    else if (*command == "close")
    {
        msgCode = MessageCode::CloseGate;
        server->CloseRecvGate();
    }
    else if (*command == "sessiondelete")
    {
        ui.PushLogData(ChangeToUCHAR(SenderCode::Command), ChangeToUINT(MessageCode::TryDisconnectAllClient));
        server->CloseRecvGate();
        server->DeleteAllSession();
        server->OpenRecvGate();
        msgCode = MessageCode::FinishDisconnectAllClient;
    }

    else if (*command == "washpipe")
    {    
        ui.PushLogData(ChangeToUCHAR(SenderCode::Command), ChangeToUINT(MessageCode::TryWashPipe));
        server->CloseRecvGate();
        //ThreadUtil::SleepMs(ThreadUtil::MilliSec * 5);
        server->WashAllPipe();
        server->OpenRecvGate();
        msgCode = MessageCode::FinishWashPipe;
    }

    ui.PushLogData(ChangeToUCHAR(SenderCode::Command), ChangeToUINT(msgCode));
}

void ServerAgent::Run()
{
    server->Start();
    ui.PushLogData(ChangeToUCHAR(SenderCode::Server), ChangeToUINT(MessageCode::Start));

    while (isRunning)
    {
        frame.FrameStart();
        cpuManager.RecordCPUState();
        memoryManager.RecordMemory();
  
        ui.InsertVaule(
            server->IsPrivateServer(),
            server->GetProtocolType(),
            server->IsRecvGateClose(),
            server->GetSessionCount(),
            cpuManager.GetCPUUsage(),
            ChangeKBToMB(memoryManager.GetState().residentMemory),
            ChangeKBToMB(memoryManager.GetState().virtualMemory),
            ChangeKBToMB(memoryManager.GetState().peakResidentMemory),
            debug.GetErrorCount()
        );
            
        ui.InputCommand();
        CommandAgent();
  
        frame.FrameEnd();
        frame.WaitFix();
    }
  
    server->Stop();
    ui.PushLogData(ChangeToUCHAR(SenderCode::Server), ChangeToUINT(MessageCode::ShutdownComplete));
    ui.Stop();
}