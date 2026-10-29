#include "BaseServer.hpp"


uint32_t MAX_SEND_COUNT = 60;
socklen_t ADDR_LEN = sizeof(sockaddr_in);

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
    logpage(resoultion, false), currLogIndex(0),
    recvGateFlag(nullptr), protocolType(nullptr), isPublicFlag(nullptr), currClientNum(nullptr),
    isCommandTyping(false), commandUI(nullptr)
{}
ServerAgent::~ServerAgent() {}

void ServerAgent::SetDebugPage()
{
    // Log box
    Position pos = {0,0};
    Position resolution = {120, 30};
    Window* window = logpage.CreateWindow(pos, resolution, "<Logs>");
    if (window == nullptr) return;

    Window::UI* log = nullptr;
    Position logLocalPos = {2, 3};
    for (int i = 0; i < 13; i++)
    {
        log = window->CreateUI(logLocalPos, ""); 
        if (log) logList.push_back(log);
        logLocalPos += {0, 2};
    }

    // Flag box
    pos = {resolution.x - 1, 0};
    resolution = {logpage.GetResolution().x - resolution.x, 30};
    window = logpage.CreateWindow(pos, resolution, "<Server States>");
    if (window == nullptr) return;

    pos = {2, 3}; // local pos
    window->CreateUI(pos, "Server State: ");
    pos += {0, 2};
    window->CreateUI(pos, "Protocol Type: ");
    pos += {0, 2};
    window->CreateUI(pos, "Recv Gate Open: ");
    pos += {0, 2};
    window->CreateUI(pos, "Num of Client: ");

    pos = {20, 3};
    isPublicFlag = window->CreateUI(pos, "");

    pos += {0, 2};
    protocolType = window->CreateUI(pos, "");

    pos += {0, 2};
    recvGateFlag = window->CreateUI(pos, "");

    pos += {0, 2};
    currClientNum = window->CreateUI(pos, "");

    
    pos = {0, 29};
    resolution = {12, 3};
    window = logpage.CreateWindow(pos, resolution, "Command: ");

    pos = {resolution.x - 1, pos.y};
    resolution = {logpage.GetResolution().x - pos.x - 1, 3};
    window = logpage.CreateWindow(pos, resolution);
    commandUI = window->CreateUI({1, 1}, "(Press Enter)");
}

void ServerAgent::AddLogLine(const std::string& logTitle, const std::string& log)
{
    if (logList.empty()) return;


    logList[currLogIndex]->log = '[' + TimeDebugger::GetTimeSTR().str() + '|' + logTitle + "]: " 
        + log;
    currLogIndex++;

    if (currLogIndex == logList.size()) currLogIndex = 0;
}

bool ServerAgent::Initialize(const char* bindAddr)
{   
    if (server == nullptr || !server->Initialize(bindAddr)) return false;
    if (!logpage.Initialize()) return false;
    if (!input.Initialize()) return false;

    SetDebugPage();
    //AddLogLine("Server", "Initialize Complete.");

    //logpage.RenderWindows();
    //wprintf(L"");
    //std::cout<< "Initialize Complete." << std::endl;
    return true;
}


void ServerAgent::InputCommand()
{
    char ch;
    if (!input.ReadChar(ch)) 
    {
        //AddLogLine("hello", "world");
        return;
    }
    // else 
    // {
    //     //printf("Input: 0x%02X\n", ch);
    // }
    
    if (ch == '\r' || ch == '\n')
    {
        if (isCommandTyping)
        {
            CommandAgent();
            commandUI->log = "(Press Enter)";
            isCommandTyping = false;
        }
        else
        {
            commandUI->log.clear();
            isCommandTyping = true;
        }
        return;
    }

    if (isCommandTyping)
    {
        if (ch == 0x08)
        {
            commandUI->log.clear();
        }
        if (ch == 127 || ch == '\b')
        {
            if (!commandUI->log.empty()) commandUI->log.pop_back();
        }
        else if (ch >= 32 && ch <= 126)
        {
            commandUI->log += ch;
        }
        //logpage.Render(true);
    }
}

void ServerAgent::CommandAgent()
{
    if (commandUI->log == "exit" || commandUI->log == "quit")
    {
        AddLogLine("Command", "Close this server...");
        isRunning = false;
    }
    else if (commandUI->log == "open")
    {
        AddLogLine("Command", "Open The Recv gate.");
        server->OpenRecvGate();
    }
    else if (commandUI->log == "close")
    {
        AddLogLine("Command", "Close The Recv gate.");
        server->CloseRecvGate();
    }

    else if (commandUI->log == "sessiondelete")
    {
        AddLogLine("Command", "Server try to disconnect all session...");
        server->CloseRecvGate();
        server->DeleteAllSession();
        server->OpenRecvGate();
        AddLogLine("Command", "Disconnect all session.");
    }
    else if (commandUI->log == "timepoint")
    {
        // std::cout << " ================ Time Point Result ================ " << std::endl;
        // std::cout << "Recv Fastest: " << recvDebugger.GetFastest().GetDuration().count() << std::endl;
        // std::cout << "Recv Latest: " << recvDebugger.GetLatest().GetDuration().count() << std::endl;
        // std::cout << "Send Fastest: " << sendDebugger.GetFastest().GetDuration().count() << std::endl;
        // std::cout << "Send Latest: " << sendDebugger.GetLatest().GetDuration().count() << std::endl;
    }
    else if (commandUI->log == "washpipe")
    {
        AddLogLine("Command", "Server try to wash all pipe...");
        server->CloseRecvGate();
        ThreadUtil::SleepMs(ThreadUtil::MilliSec * 10);
        server->WashAllPipe();
        server->OpenRecvGate();
        AddLogLine("Command", "Wash all pipe.");
    }
    else
    {
        AddLogLine("Command", "Type other command.");
    }

}

void ServerAgent::UpdateFlagData()
{
    isPublicFlag->log = server->IsPrivateServer() ? "Private" : "Public";
    protocolType->log = server->GetProtocolType() == ProtocolType::UDP ? "UDP" : "TCP";
    recvGateFlag->log = server->IsRecvGateClose() ? "Close" : "Open";
    currClientNum->log = std::to_string(server->GetSessionCount());
}
void ServerAgent::CommandLoop()
{
    AddLogLine("Server", "Hello!");
    while (isRunning)
    {
        //std::cin >> command;
        UpdateFlagData();
        InputCommand();
        logpage.Render();
        ThreadUtil::SleepMs(50);
    }
    //AddLogLine("Server", "Bye bye!");
}

