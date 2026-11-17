#ifndef SERVERUI_H
#define SERVERUI_H

#include "LogData.hpp"
#include "../../Utils/Frames/Frame.hpp"
#include "../../Utils/utils.h"

class ServerUI
{
    // UI objects
    bool isCommandTyping;
    TerminalInput input;

    Canvas canvas;
    uint16_t currLogIndex;
    std::vector<Window::UI*> logList;

    // Server State
    Window::UI* isPublicFlag;
    Window::UI* protocolType;
    Window::UI* recvGateFlag;
    Window::UI* currClientNum;

    Window::UI* CPUUsage;
    Window::UI* MemoryUsage;
    Window::UI* VirtualMemoryUsage;
    Window::UI* PeakMemoryUsage;
    
    // Worker state
    Window::UI* SessionThreadNum;
    Window::UI* ProcessThreadNum;

    Window::UI* MaxTaskNum;
    Window::UI* MaxBroadcastTaskNum;



    Window::UI* ErrorCount;
    
    void SetDebugPage();

    ThreadSafeContainor<LogData> logQueue;
    std::vector<LogData> spendList;
    
    void SpendLogQueue();
    virtual bool MakeSender(uint8_t senderID, std::string& resultSTR);
    virtual bool MakeMessage(uint32_t msgID, std::string& resultSTR);
    void MakeLogLine(const LogData& data);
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
    void AddLog(const std::string& logTitle, const std::string& log, uint32_t clientID);
    void InsertVaule(bool isPrivate, const ProtocolType type, bool recvGateClose, uint32_t currClient,
                            double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory,
                            int errorCount);
    void InsertStatic(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask);

    void InputCommand();
    void Render();

    void PushLogData(const LogData& data);
    void PushLogData(uint8_t senderCode, uint32_t messageCode, uint32_t clientCode = 0);
    const std::string* GetCommand();

    bool IsQueueEmpty();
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

    void InsertVaule(bool isPrivate, const ProtocolType type, bool recvGateClose, uint32_t currClient,
                            double cpuUsage, double memoryUsage, double virtualMemory, double peakMemory,
                            int errorCount);
    void InsertStatic(int sessionThreads, int processThreads, int maxTask, int maxBroadcastTask);



    void InputCommand();

    void PushLogData(const LogData& data);
    void PushLogData(uint8_t senderCode, uint32_t messageCode, uint32_t clientCode = 0);  
  
    const std::string* GetCommand();
};


#endif