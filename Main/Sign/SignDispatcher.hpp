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

    SignUtils(NetworkTaskPool* taskPool, SessionManager* sessionManager, NetWorkPipePool* toSendDB):
        taskPool(taskPool), sessionManager(sessionManager), toSendDB(toSendDB) {}
};


class SignDispatcher : public INetworkTaskDispatcher<SignUtils>
{
    using Handler = Packet::Result(SignDispatcher::*)(NetworkTask*, SignUtils&);
    static constexpr uint32_t MaxSize = ChangeToUINT(Packet::Type::LAST_DUMMY);
    std::array<Handler, MaxSize> handlers;

    bool EmplaceProcess(uint32_t ID, Handler handler)
    {
        if (ID >= MaxSize) return false;
        handlers[ID] = handler;
        return true;
    }


    Packet::Result LogIn(NetworkTask* task, SignUtils& utils);

public:  
    SignDispatcher(): INetworkTaskDispatcher() {}
    ~SignDispatcher(){}
    bool Initialize() override;

    Packet::Result Dispatch(uint32_t taskID, NetworkTask* task, SignUtils& utils) override
    {
        if (task == nullptr || taskID >= MaxSize || handlers[taskID] == nullptr) return Packet::Result::CALL_NULL_METHOD;
        if (task->pk.GetResult() != Packet::Result::Try) return task->pk.GetResult();
        return ((this)->*handlers[taskID])(task, utils);
    }
};

#endif