#ifndef SIGNDISPATCHER_H
#define SIGNDISPATCHER_H


#include "../../Core/Server/Packet/Packet.hpp"
#include "../../Core/Server/Dispatcher/INetworkTaskDispatcher.hpp"
#include "../../Core/Server/CoreServices.hpp"

struct SignUtils
{
    NetworkTaskPool* taskPool;
    SessionManager* sessionManager;
    NetWorkPipePool* toSendDB;
    LogResources* logResources;

    SignUtils(NetworkTaskPool* taskPool, SessionManager* sessionManager, NetWorkPipePool* toSendDB,  LogResources* logResources):
        taskPool(taskPool), sessionManager(sessionManager), toSendDB(toSendDB), logResources(logResources) 
    {}
};


class SignDispatcher : public INetworkTaskDispatcher<SignUtils>
{
    using Handler = Packet::Result(SignDispatcher::*)(NetworkTask*, SignUtils&);
    static constexpr uint32_t MaxSize = ChangeToUINT(Packet::Type::LAST_DUMMY);
    std::array<Handler, MaxSize> handlers;

    bool EmplaceProcess(uint32_t ID, Handler handler);

    
    Packet::Result ERROR_METHOD(NetworkTask* task, SignUtils& utils);
    Packet::Result Test(NetworkTask* task, SignUtils& utils);
    Packet::Result LogIn(NetworkTask* task, SignUtils& utils);

public:  
    SignDispatcher();
    ~SignDispatcher();
    bool Initialize() override;

    Packet::Result Dispatch(uint32_t taskID, NetworkTask* task, SignUtils& utils) override;
};

#endif