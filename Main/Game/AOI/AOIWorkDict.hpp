#ifndef AOIWORKDICT_H
#define AOIWORKDICT_H


#include "AOITask.hpp"
#include "../../../Core/Utils/utils.h"
struct AOIWorkDictUtils
{
    PlayerManager* playerManager;
    RoomManager* roomManager;

    AOITaskPool* taskPool;
    AOITaskPipePool* pipePool;

    AOIWorkDictUtils(PlayerManager* playerManager, RoomManager* roomManager,
        AOITaskPool* taskPool, AOITaskPipePool* pipePool):
       playerManager(playerManager), roomManager(roomManager),
       taskPool(taskPool), pipePool(pipePool)
    {}

    AOIWorkDictUtils(const AOIWorkDictUtils& other):
        playerManager(other.playerManager), roomManager(other.roomManager),
        taskPool(other.taskPool), pipePool(other.pipePool)
    {}
};

class AOIWorkDict
{
public:
    using Handler = AOITask::Result(AOIWorkDict::*)(Player*, Room*, AOITask*, AOIWorkDictUtils&);
private:
    static constexpr uint32_t MaxSize = ChangeToUINT(AOITask::Type::LAST_DUMMY);
    std::array<Handler, MaxSize> handlers;
    AOITask::Result NULL_METHOD(Player*, Room*, AOITask*, AOIWorkDictUtils&) 
    { 
        return AOITask::Result::CALL_NULL_METHOD;
    }

    bool isInitialized;
    bool EmplaceProcess(uint32_t ID, Handler handler)
    {
        if (ID >= MaxSize) return false;
        handlers[ID] = handler;
        return true;
    }


    AOITask::Result CreatePlayer(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils);
    AOITask::Result CreateRoom(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils);   
    AOITask::Result EnterRoom(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils);
    AOITask::Result Move(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils);


public:
    AOIWorkDict(): isInitialized(false)
    {
        handlers.fill(&AOIWorkDict::NULL_METHOD);
    }
    ~AOIWorkDict()
    {
        handlers.fill(&AOIWorkDict::NULL_METHOD);
    }
    bool Initialize();
    AOITask::Result Dispatch(uint32_t taskID, Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils);
};

#endif