#include "ServerUI.hpp"

bool ServerUI::isDebugMode = true;

ServerUI::ServerUI(const Resolution& resolution, bool showCanvas):
    canvas(resolution, showCanvas), currLogIndex(0),
    recvGateFlag(nullptr), protocolType(nullptr), isPublicFlag(nullptr), currClientNum(nullptr),
    isCommandTyping(false), 
    CPUUsage(nullptr), MemoryUsage(nullptr), VirtualMemoryUsage(nullptr), PeakMemoryUsage(nullptr),    
    SessionThreadNum(nullptr), ProcessThreadNum(nullptr), MaxTaskNum(nullptr), MaxBroadcastTaskNum(nullptr),
    ErrorCount(nullptr),
    commandUI(nullptr),  hasResult(false),
    logQueue(1000, 0)
{}

ServerUI::~ServerUI() {}
bool ServerUI::Initialize()
{
    if (!input.Initialize()) return false;
    if (!canvas.Initialize()) return false;
    SetDebugPage();
    return true;
}

void ServerUI::SetDebugPage()
{

    Resolution baseResolution = {150, 30};
    // Log box
    Position pos = {0,0};
    Position resolution = {baseResolution.x - 69, baseResolution.y};
    Window* window = canvas.CreateWindow(pos, resolution, "<Logs>");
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
    resolution = {35, baseResolution.y};
    window = canvas.CreateWindow(pos, resolution, "<Server States>");
    if (window == nullptr) return;

    pos = {2, 3}; // local pos
    Position resultPos = {20, 3}; 
    uint32_t gapY = 2;

    window->CreateUI(pos, "Server State: ");
    isPublicFlag = window->CreateUI(resultPos, "");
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
    
    // Worker
    pos = {baseResolution.x - 36, 0};
    resolution = {35, baseResolution.y};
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

    window->CreateUI(pos, "Broadcast Packet: ");
    MaxBroadcastTaskNum = window->CreateUI(resultPos, "");
    pos += {0, gapY}; resultPos += {0, gapY};

    pos = {2, 27}; // local pos
    resultPos = {20, 27}; 
    window->CreateUI(pos, "Error Count: ");
    ErrorCount = window->CreateUI(resultPos, "");

    // command 
    pos = {0, 29};
    resolution = {12, 3};
    window = canvas.CreateWindow(pos, resolution, "Command: ");

    pos = {resolution.x - 1, pos.y};
    resolution = {canvas.GetResolution().x - pos.x - 1, 3};
    window = canvas.CreateWindow(pos, resolution);
    commandUI = window->CreateUI({1, 1}, "(Press Enter)");
}

void ServerUI::PushLogData(const LogData& data) { logQueue.Push(data); }
void ServerUI::PushLogData(uint8_t senderCode, uint32_t messageCode, uint32_t clientCode) 
{ 
    LogData data{senderCode, messageCode, clientCode};
    logQueue.Push(data); 
}
void ServerUI::SpendLogQueue()
{
    if (!logQueue.PopChunk(spendList, 7)) return;
    for (auto& logData : spendList) MakeLogLine(logData);
    spendList.clear();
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
bool ServerUI::MakeMessage(uint32_t msgID, std::string& resultSTR)
{
    switch(static_cast<MessageCode>(msgID))
    {
    case MessageCode::Start:
        resultSTR = "Start Server.";
        break;
    case MessageCode::TryShutdown:
        resultSTR = "Try Shutdown this server...";
        break;
    case MessageCode::ShutdownComplete:
        resultSTR = "Shutdown this server.";
        break;

    case MessageCode::CloseGate:
        resultSTR = "Close recv gate...";
        break;
    case MessageCode::OpenGate:
        resultSTR = "Open recv gate...";
        break;
    case MessageCode::CommandError:
        resultSTR = "Type Other Command.";
        break;

    case MessageCode::TryDisconnectAllClient:
        resultSTR = "Try to disconnect all session...";
        break;
    case MessageCode::FinishDisconnectAllClient:
        resultSTR = "Disconnect all session.";
        break;

    case MessageCode::TryWashPipe:
        resultSTR = "Try to wash all pipe...";
        break;

    case MessageCode::FinishWashPipe:
        resultSTR = "Wash all pipe.";
        break;

    default:
        return false;
    }   
    return true;
}

void ServerUI::MakeLogLine(const LogData& data)
{
    std::string sender;
    std::string msg;
    if (!MakeSender(data.senderCode, sender))  sender = "Unknown (" + std::to_string(data.senderCode) + ')';
    if(!MakeMessage(data.msgCode, msg))  msg = "Undefined Message. (" + std::to_string(data.msgCode) + ')';
    AddLogLine(sender, msg, data.userID);
}

void ServerUI::AddLogLine(const std::string& logTitle, const std::string& log, uint32_t clientID)
{
    // 실제로 로그를 넣는 부분. 락 없음.
    if (logList.empty() || !isDebugMode) return;

    logList[currLogIndex]->log = '[' + TimeDebugger::GetTimeSTR().str() + '|' + logTitle + "]: " + log;
    if (clientID != 0) logList[currLogIndex]->log += ' ' + "(Client: " + std::to_string(clientID) + ')';
    currLogIndex++;

    if (currLogIndex == logList.size()) currLogIndex = 0;
}


void ServerUI::InsertVaule(bool isPrivate, const ProtocolType type, bool recvGateClose, uint32_t currClient,
                            double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory,
                            int errorCount)
{
    //std::lock_guard<std::mutex> lock(flag_mtx);
    isPublicFlag->log = isPrivate ? "Private" : "Public";
    protocolType->log = type == ProtocolType::UDP ? "UDP" : "TCP";
    recvGateFlag->log = recvGateClose ? "Close" : "Open";
    currClientNum->log = std::to_string(currClient);

    CPUUsage->log = ToString(cpuUsage, 3);
    MemoryUsage->log = ToString(memoryUsage, 2);
    VirtualMemoryUsage->log = ToString(virtualMemory, 2);
    PeakMemoryUsage->log = ToString(peakMemory, 2);

    ErrorCount->log = ToString(errorCount);
}

void ServerUI::InsertStatic(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask)
{
    //std::mutex worker_mtx;
    SessionThreadNum->log = ToString(sessionThreads);
    ProcessThreadNum->log = ToString(processThreads);
    MaxTaskNum->log = ToString(maxTask);
    MaxBroadcastTaskNum->log = ToString(maxBroadcastTask);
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
            commandResult = commandUI->log;
            commandUI->log = "(Press Enter)";
            isCommandTyping = false;
            hasResult = true;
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
const std::string* ServerUI::GetCommand()
{
    if (!hasResult) return nullptr;
    hasResult = false;
    return &commandResult;
}

void ServerUI::AddLog(const std::string& logTitle, const std::string& log, uint32_t clientID)
{
    if (!isDebugMode) return;
    AddLogLine(logTitle, log, clientID);
}

void ServerUI::Render() 
{ 
    SpendLogQueue();
    canvas.Render();
}
bool ServerUI::IsQueueEmpty() {return logQueue.IsEmpty();}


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

    while (!serverUI.IsQueueEmpty())
    {
        serverUI.Render();
    }
}

void UISystem::InsertVaule(bool isPrivate, const ProtocolType type, bool recvGateClose, uint32_t currClient,
                            double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory,
                            int errorCount)
{
    serverUI.InsertVaule(isPrivate, type, recvGateClose, currClient,
                            cpuUsage, memoryUsage, virtualMemory, peakMemory,
                            errorCount);
}

void UISystem::InsertStatic(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask)
{
    serverUI.InsertStatic(sessionThreads, processThreads, maxTask, maxBroadcastTask);
}

void UISystem::PushLogData(const LogData& data) {serverUI.PushLogData(data);}
void UISystem::PushLogData(uint8_t senderCode, uint32_t messageCode, uint32_t clientCode) {serverUI.PushLogData(senderCode, messageCode, clientCode);}
void UISystem::InputCommand() {serverUI.InputCommand();}
const std::string* UISystem::GetCommand() {return serverUI.GetCommand();}