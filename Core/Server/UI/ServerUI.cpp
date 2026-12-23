#include "ServerUI.hpp"

LogResources::LogResources(size_t poolSize, size_t pipeCapacity): pool(poolSize, INFINITE), pipe(pipeCapacity, INFINITE) {}
bool LogResources::Initialize()
{
    return pool.Initialize();
}
LogData* LogResources::Acquire() {return pool.Acquire();}
bool LogResources::Release(LogData* log) {return pool.Release(log, true);}

bool LogResources::PushLog(LogData* log) {return pipe.Push(log);}
bool LogResources::PushLog(uint8_t sender, const std::string& content, uint32_t clientID)
{
    LogData* data = Acquire();
    if (data == nullptr) return false;
    data->senderCode = sender;
    data->content = content;
    data->userID = clientID;
    return pipe.Push(data);
}
bool LogResources::PopChunk(std::vector<LogData*>& list, size_t chunkSize) {return pipe.PopChunk(list, chunkSize);}
bool LogResources::IsPipeEmpty() {return pipe.IsEmpty();}


const uint32_t logNum = 2000;
Resolution basicResolution = {180, 50};
bool ServerUI::isDebugMode = true;

ServerUI::ServerUI(const Resolution& resolution, bool showCanvas):
    canvas(resolution, showCanvas), currLogIndex(0),
    port(nullptr), IP(nullptr),
    recvGateFlag(nullptr), protocolType(nullptr), currClientNum(nullptr),
    isCommandTyping(false), 
    CPUUsage(nullptr), MemoryUsage(nullptr), VirtualMemoryUsage(nullptr), PeakMemoryUsage(nullptr),    
    SessionThreadNum(nullptr), ProcessThreadNum(nullptr), MaxTaskNum(nullptr),
    totalEventCount(nullptr), avgEventCount(nullptr),
    commandUI(nullptr),  hasResult(false),
    latencyAvg(nullptr), p95(nullptr), p99(nullptr), maxLatency(nullptr),
    logResources(logNum, logNum)
{}

ServerUI::~ServerUI() {}
bool ServerUI::Initialize()
{
    if (!logResources.Initialize()) return false;
    if (!input.Initialize()) return false;
    if (!canvas.Initialize()) return false;
    SetDebugPage();
    return true;
}

void ServerUI::SetDebugPage()
{
    Resolution baseResolution = {canvas.GetResolution().x, canvas.GetResolution().y - 10};

    // Log box
    Position pos = {0,0};
    Position resolution = {baseResolution.x - 69, baseResolution.y - 2};
    Window* window = canvas.CreateWindow(pos, resolution, "<Logs>");
    if (window == nullptr) return;

    Window::UI* log = nullptr;
    Position logLocalPos = {2, 3};
    for (int i = 0; i < 17; i++)
    {
        log = window->CreateUI(logLocalPos, ""); 
        if (log) logList.push_back(log);
        logLocalPos += {0, 2};
    }

    // Flag box
    pos = {resolution.x - 1, 0};
    resolution = {35,  1 + baseResolution.y / 2};
    window = canvas.CreateWindow(pos, resolution, "<Server States>");
    if (window == nullptr) return;

    pos = {2, 3}; // local pos
    Position resultPos = {18, 3}; 
    uint32_t gapY = 2;
    
    window->CreateUI(pos, "Name: ");
    serverName = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Port: ");
    port = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "IP: ");
    IP = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Protocol Type: ");
    protocolType = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Recv Gate Open: ");
    recvGateFlag = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Num of Client: ");
    currClientNum = window->CreateUI(resultPos, "");
    pos += {0, gapY + 1}; resultPos += {0, gapY + 1};

    window->CreateUI(pos, "Error Count: ");
    ErrorCount = window->CreateUI(resultPos, "");
    
    // Worker
    pos = {baseResolution.x - 36, 0};
    resolution = {35, 1 + baseResolution.y / 2};
    window = canvas.CreateWindow(pos, resolution, "<Worker States>");
    if (window == nullptr) return;

    pos = {2, 3}; // local pos
    resultPos = {20, 3}; 

    window->CreateUI(pos, "R/S Thread: ");
    SessionThreadNum = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Process Thread: ");
    ProcessThreadNum = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Task Packet: ");
    MaxTaskNum = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Total event: ");
    totalEventCount = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Avg event (sec): ");
    avgEventCount = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    // cpu state
    pos = {baseResolution.x - 70, baseResolution.y / 2};
    resolution = {35, (baseResolution.y / 2) - 2};
    window = canvas.CreateWindow(pos, resolution, "<CPU State>");

    pos = {2, 3}; // local pos
    resultPos = {20, 3}; 

    window->CreateUI(pos, "CPU Usage: ");
    CPUUsage = window->CreateUI(resultPos, "");
    window->CreateUI(resultPos + Position{7, 0}, " %");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Memory Usage: ");
    MemoryUsage = window->CreateUI(resultPos, "");
    window->CreateUI(resultPos + Position{7, 0}, " MB");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Virtual Memory: ");
    VirtualMemoryUsage = window->CreateUI(resultPos, "");
    window->CreateUI(resultPos + Position{7, 0}, " MB");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Peak Memory: ");
    PeakMemoryUsage = window->CreateUI(resultPos, "");
    window->CreateUI(resultPos + Position{7, 0}, " MB");
    pos += {0, gapY}; resultPos += {0, gapY};


    // latency
    pos = {baseResolution.x - 36, baseResolution.y / 2};
    resolution = {35, (baseResolution.y / 2) - 2};
    window = canvas.CreateWindow(pos, resolution, "<Latency> (ms)");

    pos = {2, 3}; // local pos
    resultPos = {20, 3}; 

    window->CreateUI(pos, "Avg Latency: ");
    latencyAvg = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Percent 95: ");
    p95 = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Percent 99: ");
    p99 = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    window->CreateUI(pos, "Max Latency: ");
    maxLatency = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};


    // command 
    pos = {0, baseResolution.y - 3};
    resolution = {12, 3};
    window = canvas.CreateWindow(pos, resolution, "Command: ");

    pos = {resolution.x - 1, pos.y};
    resolution = {canvas.GetResolution().x - pos.x - 1, 3};
    window = canvas.CreateWindow(pos, resolution);
    commandUI = window->CreateUI({1, 1}, "(Press Enter)");
}

void ServerUI::PushLogData(LogData* data) {logResources.PushLog(data);}
void ServerUI::PushLogData(uint8_t senderCode, const std::string& content, uint32_t clientCode) { logResources.PushLog(senderCode, content, clientCode); }
void ServerUI::SpendLogQueue()
{
    if (!logResources.PopChunk(spendList, logNum)) return;
    for (LogData* logData : spendList) 
    {
        if (logData == nullptr) continue;
        MakeLogLine(logData);
        logResources.Release(logData);
    }
    spendList.clear();
}

void ServerUI::MakeLogLine(LogData* data)
{
    std::string sender;
    if (!MakeSender(data->senderCode, sender))  sender = "Unknown (" + std::to_string(data->senderCode) + ')';
    AddLogLine(sender, data->content, data->userID);
}

bool ServerUI::MakeSender(uint8_t senderID, std::string& resultSTR)
{
    switch(static_cast<SenderCode>(senderID))
    {
    case SenderCode::Server:
        resultSTR =  "Server";
        break;
    case SenderCode::Command:
        resultSTR = "Command";
        break;
    case SenderCode::System:
        resultSTR = "System";
        break;
    default:
        return false;
    }
    return true;
}

void ServerUI::AddLogLine(const std::string& sender, const std::string& content, uint32_t clientID)
{
    // 실제로 로그를 넣는 부분. 락 없음.
    if (logList.empty() || !isDebugMode) return;
    if (currLogIndex == 0) ClearAllLog();

    logList[currLogIndex]->content = '[' + TimeDebugger::GetTimeSTR().str() + '|' + sender + "]: " + content;
    if (clientID != 0) 
    {
        logList[currLogIndex]->content += + " (ID: " + std::to_string(clientID) + ')';
    }
    currLogIndex++;

    if (currLogIndex == logList.size()) currLogIndex = 0;
}

void ServerUI::SetServerName(const std::string& name)
{
    serverName->content = name;
}


void ServerUI::UpdateServer(uint16_t port, const sockaddr_in& addr, const ProtocolType type, bool recvGateClose, uint32_t currClient, int errorCount)
{
    //std::lock_guard<std::mutex> lock(flag_mtx);
    this->port->content = ToString(port);
    char ip[INET_ADDRSTRLEN]{};
    inet_ntop(AF_INET, &addr.sin_addr, ip, sizeof(ip));
    IP->content = ip;

    protocolType->content = type == ProtocolType::UDP ? "UDP" : "TCP";
    recvGateFlag->content = recvGateClose ? "Close" : "Open";
    currClientNum->content = std::to_string(currClient);
    ErrorCount->content = ToString(errorCount);
}


void ServerUI::UpdateWorker(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask)
{
    //std::mutex worker_mtx;
    SessionThreadNum->content = ToString(sessionThreads);
    ProcessThreadNum->content = ToString(processThreads);
    MaxTaskNum->content = ToString(maxTask + maxBroadcastTask);
}
void ServerUI::UpdateEventCount(int total, double avg)
{
    totalEventCount->content = ToString(total);
    avgEventCount->content = ToString(avg, 2);
}

void ServerUI::UpdateCPU(double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory)
{
    CPUUsage->content = ToString(cpuUsage, 3);
    MemoryUsage->content = ToString(memoryUsage, 2);
    VirtualMemoryUsage->content = ToString(virtualMemory, 2);
    PeakMemoryUsage->content = ToString(peakMemory, 2);
}

void ServerUI::UpdateLatency(double avg, double percent95, double percent99, double max)
{
    latencyAvg->content = ToString(avg, 4);
    p95->content = ToString(percent95, 4);
    p99->content = ToString(percent99, 4);
    maxLatency->content = ToString(max, 4);
}


void ServerUI::InputCommand()
{
    char ch;
    if (!input.ReadChar(ch)) 
    {
        //AddLogLine("hello", "world", 0);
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
            commandResult = commandUI->content;
            commandUI->content = "(Press Enter)";
            isCommandTyping = false;
            hasResult = true;
        }
        else
        {
            commandUI->content.clear();
            isCommandTyping = true;
        }
        return;
    }

    if (isCommandTyping)
    {
        if (ch == 0x08)
        {
            commandUI->content.clear();
        }
        if (ch == 127 || ch == '\b')
        {
            if (!commandUI->content.empty()) commandUI->content.pop_back();
        }
        else if (ch >= 32 && ch <= 126)
        {
            commandUI->content += ch;
        }
        //logpage.Render(true);
    }
}
void ServerUI::AddLog(const std::string& logTitle, const std::string& log, uint32_t clientID)
{
    if (!isDebugMode) return;
    AddLogLine(logTitle, log, clientID);
}

const std::string* ServerUI::GetCommand()
{
    if (!hasResult) return nullptr;
    hasResult = false;
    return &commandResult;
}
LogResources* ServerUI::GetLogResources() {return &logResources;}
bool ServerUI::IsPipeEmpty() {return logResources.IsPipeEmpty();}

void ServerUI::ClearAllLog()
{
    for (auto* log : logList) 
    {
        if (log == nullptr) continue;
        log->content.clear();
    }
}
void ServerUI::Render() 
{ 
    SpendLogQueue();
    canvas.Render();
}


UISystem::UISystem(const Resolution& resolution, bool showCanvas):
    Thread(0),
    serverUI(resolution, showCanvas),
    frame(60)
{}

UISystem::~UISystem() {}

bool UISystem::Initialize() { return serverUI.Initialize(); }

void UISystem::Work()
{
    while (isRunning)
    {
        frame.FrameStart();
        
        serverUI.Render();
    
        frame.FrameEnd();
        frame.WaitFix();
    }

    while (!serverUI.IsPipeEmpty())
    {
        serverUI.Render();
    }
}

void UISystem::SetServerName(const std::string& name)
{
    serverUI.SetServerName(name);
}
void UISystem::UpdateServer(uint16_t port, const sockaddr_in& addr, const ProtocolType type, bool recvGateClose, uint32_t currClient, int errorCount)
{
    serverUI.UpdateServer(port, addr, type, recvGateClose, currClient, errorCount);
}
void UISystem::UpdateWorker(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask)
{
    serverUI.UpdateWorker(sessionThreads, processThreads, maxTask, maxBroadcastTask);
}
void UISystem::UpdateEventCount(int total, double avg)
{
    serverUI.UpdateEventCount(total, avg);
}
void UISystem::UpdateCPU(double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory)
{
    serverUI.UpdateCPU(cpuUsage, memoryUsage, virtualMemory, peakMemory);
}
void UISystem::UpdateLatency(double avg, double percent95, double percent99, double max)
{
    serverUI.UpdateLatency(avg, percent95, percent99, max);
}


void UISystem::PushLogData(LogData* data) {serverUI.PushLogData(data);}
void UISystem::PushLogData(uint8_t sender,  const std::string& content, uint32_t clientCode) {serverUI.PushLogData(sender, content, clientCode);}
void UISystem::InputCommand() {serverUI.InputCommand();}
const std::string* UISystem::GetCommand() {return serverUI.GetCommand();}
