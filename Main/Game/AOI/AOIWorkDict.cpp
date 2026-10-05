#include "AOIWorkDict.hpp"

AOITask::Result AOIWorkDict::Dispatch(uint32_t taskID, Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils)
{
    if (taskID >= MaxSize || handlers[taskID] == nullptr) return NULL_METHOD(player, room, task, utils);
    return (this->*handlers[taskID])(player, room, task, utils);
}   

bool AOIWorkDict::Initialize()
{
    if (isInitialized) return false;

    EmplaceProcess(ChangeToUINT(AOITask::Type::NewPlayer), &AOIWorkDict::CreatePlayer);
    EmplaceProcess(ChangeToUINT(AOITask::Type::CreateRoom), &AOIWorkDict::CreateRoom);
    EmplaceProcess(ChangeToUINT(AOITask::Type::EnterRoom), &AOIWorkDict::EnterRoom);
    EmplaceProcess(ChangeToUINT(AOITask::Type::Move), &AOIWorkDict::Move);

    isInitialized = true;
    return true;
}

AOITask::Result AOIWorkDict::CreatePlayer(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils)
{
    Player* newOne = utils.playerManager->CreatePlayer(task->sessionID);
    if (newOne == nullptr) return AOITask::Result::Fail;
    return AOITask::Result::Success;
}

AOITask::Result AOIWorkDict::CreateRoom(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils)
{
    if (player == nullptr) return AOITask::Result::Fail;

    Room* newRoom = utils.roomManager->CreateRoom();
    if (newRoom == nullptr) return AOITask::Result::Fail;

    newRoom->EnterPlayer(player);
    newRoom->SetHost(player);
    
    return AOITask::Result::Success;
}

AOITask::Result AOIWorkDict::EnterRoom(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils)
{
    if (player == nullptr || room == nullptr) return AOITask::Result::Fail;
    room->EnterPlayer(player);
    return AOITask::Result::Success; 
}

AOITask::Result AOIWorkDict::Move(Player* player, Room* room, AOITask* task, AOIWorkDictUtils& utils)
{
    player->Teleport(task->data.pos);
    return AOITask::Result::Success;
}

