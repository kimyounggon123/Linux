#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include <random>
#include "IManager.hpp"
#include "../Session/BasicSession.hpp"
#include "../UI/ServerUI.hpp"

class SessionManager : public IManager
{
    LogResources* log;
    std::atomic<uint32_t> nextID;
    ThreadElementRegistry<uint32_t, BasicSession> allSessions;
    ThreadSafeContainor<BasicSession*> deletedSessionList;
    //auto FindSessionBasicMapIterator(const uint32_t id);
    
    void CheckHeartBeats();
    void DeleteSessionLoop();
    bool DeleteSessionInBasicMap(uint32_t id);
protected:
    bool useHeartbeat;

    std::chrono::milliseconds timeoutDurationMs;
    virtual void PendDeleteExtraProcess(BasicSession* session) {}
public:
    SessionManager(bool useHeartbeat, uint32_t timeOutMs = 60000):
        log(nullptr),
        useHeartbeat(useHeartbeat), 
        timeoutDurationMs(timeOutMs), nextID(1) {}
    virtual ~SessionManager() 
    {
        deletedSessionList.Clear();   
    }

    // 1. 일단 allSession에 등록
    bool AddSessionInBasicMap(std::unique_ptr<BasicSession> session_ptr);
    bool PendDelete(BasicSession* session);
    bool PendDelete(const uint32_t id);

    BasicSession* FindSession(const uint32_t id);
    TokenValue GenerateUDPToken();

    void PendDeleteAllSession();
    void Process() override;

    size_t GetSessionCount() {return allSessions.GetSize();}
    const uint64_t GetHeartbeatLimit() {return timeoutDurationMs.count();}

    void UseUI(LogResources* log) {this->log = log;}
};


#endif