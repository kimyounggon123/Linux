#include "BaseServer.hpp"


const uint32_t MAX_SEND_COUNT = 60;
const socklen_t ADDR_LEN = sizeof(sockaddr_in);
InformationInThread g_threadInfo;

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

BaseServer::BaseServer(int domain, ProtocolType protocol, bool privateServerFlag, uint16_t port, uint32_t threadPoolCount, 
                        bool useHeartbeats, uint32_t timeOutMs):
        domain(domain), protocol(protocol), privateServerFlag(privateServerFlag), isRecvGateClose(false),
        port(port), 
        threadPoolCount(threadPoolCount), sock(-1), addr{},
        sessionManager(useHeartbeats, timeOutMs),
        managers(),
        taskWorkerComponent(threadPoolCount, 200, 200, 200),
        services(taskWorkerComponent.GetRequestPipePool(), taskWorkerComponent.GetResponsePipePool(), taskWorkerComponent.GetBroadcastPipePool(), 
        taskWorkerComponent.GetNetworkTaskPool(), taskWorkerComponent.GetBroadcastTaskPool(), &sessionManager),
        latency(1024)
        //dispatcher(services, ComponentConnections{db.GetConnection(), aoi.GetConnection()})
{}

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
    isRunning(true), stopwatch(), total_sec(0),
    server(std::move(ptr)), 
    ui(resoultion, false),
    logResources(nullptr),
    frame(60),
    latency(server->GetLatency()), cpuManager(server->GetCPUManager()), memoryManager(server->GetMemoryManager()),
    framecount(0)
{}
ServerAgent::~ServerAgent() 
{
}

bool ServerAgent::Initialize(const std::string& name, const char* bindAddr)
{   
    if (server == nullptr) return false;

    if (!ui.Initialize()) return false;
    ui.SetServerName(name);
    logResources = ui.GetLogResources();

    server->UseLogResources(logResources);
    if (!server->Initialize(bindAddr)) return false;

    if (!latency || !cpuManager || !memoryManager) return false;

    ui.UpdateWorker(server->GetSessionThreadCount(), server->GetProcessThreadCount(), server->GetTaskCount(), server->GetBroadcastTaskCount());
    ui.Start();
    return true;
}

void ServerAgent::CommandAgent()
{
    const std::string* command = ui.GetCommand();
    if (command == nullptr) return;

    uint8_t senderCode = ChangeToUCHAR(SenderCode::Command);

    if (*command == "exit" || *command == "quit")
    {
        logResources->PushLog(senderCode, "Try close this server...");
        isRunning = false;
    }
    else if (*command == "open")
    {
        logResources->PushLog(senderCode, "Open Recv gate.");
        server->OpenRecvGate();
    }
    else if (*command == "close")
    {
        logResources->PushLog(senderCode, "Close Recv gate.");
        server->CloseRecvGate();
    }
    else if (*command == "sessiondelete")
    {
        ui.PushLogData(senderCode, "Try to delete all session...");

        server->CloseRecvGate();
        server->DeleteAllSession();
        server->OpenRecvGate();
        logResources->PushLog(senderCode, "Delete all session...");
    }

    else if (*command == "washpipe")
    {    
        ui.PushLogData(senderCode, "Try to wash pipe...");
        server->CloseRecvGate();
        server->WashAllPipe();
        server->OpenRecvGate();
        logResources->PushLog(senderCode, "Wash all pipe...");
    }
    else 
    {
        logResources->PushLog(senderCode,  "Type other command.");
    }
}

void ServerAgent::Run()
{
    stopwatch.Reset();
    server->Start();
    ui.PushLogData(ChangeToUCHAR(SenderCode::Server), "Start the server");

    int totalEventCount;
    double avg_per_sec;
    while (isRunning)
    {
        frame.FrameStart();

        stopwatch.EndRecording();

        if (stopwatch.GetDurationMs() > 1s)
        {
            total_sec++;

            cpuManager->RecordCPUState();
            memoryManager->RecordMemory();

            ui.UpdateServer(
                server->GetPort(),
                server->GetAddr(),
                server->GetProtocolType(),
                server->IsRecvGateClose(),
                server->GetSessionCount(),
                debug.GetErrorCount()
            );
            
            ui.UpdateCPU(
                cpuManager->GetCPUUsage(),
                ChangeKBToMB(memoryManager->GetState().residentMemory),
                ChangeKBToMB(memoryManager->GetState().virtualMemory),
                ChangeKBToMB(memoryManager->GetState().peakResidentMemory)
            );

            
            totalEventCount = g_threadInfo.GetTotalEventCount();
            avg_per_sec = (total_sec > 0) ? static_cast<double>(totalEventCount) / total_sec : 0.0;
            ui.UpdateEventCount(totalEventCount, avg_per_sec);
  

            ltc = latency->GetLatency();
            ui.UpdateLatency(ltc.avg, ltc.P95, ltc.P99, ltc.Max);
            latency->Resize();

            framecount = 0;

            stopwatch.Reset();
        }
        
        ui.InputCommand();
        CommandAgent();

        frame.FrameEnd();

        framecount++;
        frame.WaitFix();
    }
  
    server->Stop();
    ui.PushLogData(ChangeToUCHAR(SenderCode::Server), "Shutdown this server.");
    ui.Stop();
}