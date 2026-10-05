#ifndef DATABASEDISPATCHER_H
#define DATABASEDISPATCHER_H

#include "../../Core/Server/Packet/Packet.hpp"
#include "../../Core/Server/Dispatcher/INetworkTaskDispatcher.hpp"
#include "../../Core/Server/CoreServices.hpp"
#include "DBAccountPool.hpp"

struct DatabaseUtils
{
    MariaControlList* mariaList;
    RedisControl* redis;

    DatabaseUtils(): mariaList(nullptr), redis(nullptr) {}
    DatabaseUtils(MariaControlList* mariaList, RedisControl* redis):
        mariaList(mariaList), redis(redis)  {}
    DatabaseUtils(const DatabaseUtils& other):
        mariaList(other.mariaList), redis(other.redis)
    {}
    void Clear()
    {
        mariaList = nullptr;
        redis = nullptr;
    }
};


class DatabaseDispatcher : public INetworkTaskDispatcher<DatabaseUtils>
{

    using Handler = Packet::Result(DatabaseDispatcher::*)(NetworkTask*, DatabaseUtils&);
    static constexpr uint32_t MaxSize = ChangeToUINT(Packet::Type::LAST_DUMMY);
    std::array<Handler, MaxSize> handlers;

    bool EmplaceProcess(uint32_t ID, Handler handler)
    {
        if (ID >= MaxSize) return false;
        handlers[ID] = handler;
        return true;
    }


    Packet::Result LogIn(NetworkTask* task, DatabaseUtils& utils);
public:  
    DatabaseDispatcher(): INetworkTaskDispatcher() {}
    ~DatabaseDispatcher(){}
    bool Initialize() override;

    Packet::Result Dispatch(uint32_t taskID, NetworkTask* task, DatabaseUtils& utils) override
    {
        if (task == nullptr || taskID >= MaxSize || handlers[taskID] == nullptr) return Packet::Result::CALL_NULL_METHOD;
        if (task->pk.GetResult() != Packet::Result::Try) return task->pk.GetResult();
        return ((this)->*handlers[taskID])(task, utils);
    }
};

#endif