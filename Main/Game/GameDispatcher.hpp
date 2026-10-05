#ifndef GAMEDISPATCHER_H
#define GAMEDISPATCHER_H

#include "../../Core/Server/Packet/Packet.hpp"
#include "../../Core/Server/Dispatcher/INetworkTaskDispatcher.hpp"
#include "../../Core/Server/CoreServices.hpp"
#include "AOI/AOITask.hpp"

struct GameUtils
{
    AOITaskPool* aoiTaskPool;
    AOITaskPipePool* aoiPipe;

    GameUtils(AOITaskPool* aoiTaskPool, AOITaskPipePool* aoiPipe):
            aoiTaskPool(aoiTaskPool), aoiPipe(aoiPipe)
        {}

    // AOITask* GetTask() {  return aoiTaskPool != nullptr ? aoiTaskPool->Acquire() : nullptr; }
    // bool InsertTask(const uint32_t shardID, AOITask* task) { return aoiPipe != nullptr ? aoiPipe->Push(shardID, task) : false; }
};


class GameDispatcher : public INetworkTaskDispatcher<GameUtils>
{
    using Handler = Packet::Result(GameDispatcher::*)(NetworkTask*, GameUtils&);
    static constexpr uint32_t MaxSize = ChangeToUINT(Packet::Type::LAST_DUMMY);
    std::array<Handler, MaxSize> handlers;

    bool EmplaceProcess(uint32_t ID, Handler handler)
    {
        if (ID >= MaxSize) return false;
        handlers[ID] = handler;
        return true;
    }

    Packet::Result LogIn(NetworkTask* task, GameUtils& utils);
public:  
    GameDispatcher(): INetworkTaskDispatcher() {}
    ~GameDispatcher(){}
    bool Initialize() override;

    Packet::Result Dispatch(uint32_t taskID, NetworkTask* task, GameUtils& utils) override
    {
        if (task == nullptr || taskID >= MaxSize || handlers[taskID] == nullptr) return Packet::Result::CALL_NULL_METHOD;
        if (task->pk.GetResult() != Packet::Result::Try) return task->pk.GetResult();
        return ((this)->*handlers[taskID])(task, utils);
    }
};

#endif