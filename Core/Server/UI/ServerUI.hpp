#ifndef SERVERUI_H
#define SERVERUI_H

#include "LogData.hpp"
#include "../../Utils/Time/Frame.hpp"
#include "../../Utils/utils.h"


//using LogPipe = ThreadSafeContainor<LogData>;
class LogResources
{
public:
    using Pipe = ThreadSafeContainor<LogData*>;
    using Pool = CachePool<LogData>;
private:
    Pool pool;
    Pipe pipe;
public:
    LogResources(size_t poolSize, size_t pipeCapacity);
    ~LogResources() = default;

    bool Initialize();
    LogData* Acquire();
    bool Release(LogData* log);

    bool PushLog(LogData* log);
    bool PushLog(uint8_t sender, const std::string& content, uint32_t clientID = 0);
    bool PopChunk(std::vector<LogData*>& list, size_t chunkSize);

    bool IsPipeEmpty();
};



class ServerUI
{
    // UI objects
    bool isCommandTyping;
    TerminalInput input;

    Canvas canvas;
    uint16_t currLogIndex;
    std::vector<Window::UI*> logList;

    // Server State
    Window::UI* serverName;
    Window::UI* port;
    Window::UI* IP;
    Window::UI* protocolType;
    Window::UI* recvGateFlag;
    Window::UI* currClientNum;

    Window::UI* ErrorCount;

    // cpu update
    Window::UI* CPUUsage;
    Window::UI* MemoryUsage;
    Window::UI* VirtualMemoryUsage;
    Window::UI* PeakMemoryUsage;
    
    // Worker state
    Window::UI* SessionThreadNum;
    Window::UI* ProcessThreadNum;
    Window::UI* MaxTaskNum;
    Window::UI* totalEventCount;
    Window::UI* avgEventCount;

    // latency state
    Window::UI* Runtime;
    Window::UI* latencyAvg;
    Window::UI* p95;
    Window::UI* p99;
    Window::UI* maxLatency;
    
    void SetDebugPage();

    LogResources logResources;
    std::vector<LogData*> spendList;
    
    void SpendLogQueue();
    virtual bool MakeSender(uint8_t senderID, std::string& resultSTR);
    void MakeLogLine(LogData* data);
    void AddLogLine(const std::string& logTitle, const std::string& log, uint32_t clientID);
    Window::UI* commandUI;

    bool hasResult;
    std::string commandResult;

    std::mutex flag_mtx;
protected:
    static bool isDebugMode;

public:
    ServerUI(const Resolution& resolution, bool showCanvas);
    ServerUI(const ServerUI&) = delete;
    ServerUI& operator=(const ServerUI&) = delete;
    ~ServerUI();

    bool Initialize();

    // Update UI
    void AddLog(const std::string& sender, const std::string& content, uint32_t clientID);

    void SetServerName(const std::string& name);
    void UpdateServer(uint16_t port, const sockaddr_in& addr, const ProtocolType type, bool recvGateClose, uint32_t currClient, int errorCount);
    void UpdateWorker(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask);
    void UpdateEventCount(int total, double avg);
    void UpdateCPU(double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory);
    void UpdateLatency(double avg, double percent95, double percent99, double max);

    void InputCommand();
    void Render();

    void PushLogData(LogData* data);
    void PushLogData(uint8_t senderCode, const std::string& content, uint32_t clientCode = 0);
    const std::string* GetCommand();

    LogResources* GetLogResources();
    bool IsPipeEmpty();

    void ClearAllLog();
};

#include "../../Utils/Thread/ThreadPool.hpp"
class UISystem : public Thread
{
    ServerUI serverUI;  
    Frame frame; 

    void Work() override;
public:
    UISystem(const Resolution& resolution, bool showCanvas);
    UISystem(const UISystem&) = delete;
    UISystem& operator=(const UISystem&) = delete;
    ~UISystem();

    bool Initialize() override;

    void SetServerName(const std::string& name);
    void UpdateServer(uint16_t port, const sockaddr_in& addr, const ProtocolType type, bool recvGateClose, uint32_t currClient, int errorCount);
    void UpdateWorker(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask);
    void UpdateEventCount(int total, double avg);
    void UpdateCPU(double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory);
    void UpdateLatency(double avg, double percent95, double percent99, double max);
    
    void InputCommand();

    void PushLogData(LogData* data);
    void PushLogData(uint8_t sender, const std::string& content, uint32_t clientCode = 0);  
    const std::string* GetCommand();

    LogResources* GetLogResources() {return serverUI.GetLogResources();}   
};

extern Resolution basicResolution;
#endif