#include "GameDispatcher.hpp"

bool GameDispatcher::EmplaceProcess(uint32_t ID, Handler handler)
{
    if (ID >= MaxSize) return false;
    handlers[ID] = handler;
    return true;
}



bool GameDispatcher::Initialize()
{
    if (isInitialized) return false;
    
    EmplaceProcess(ChangeToUINT(Packet::Type::HelloNewClient), &GameDispatcher::LogIn);

    isInitialized = true;
    return true;
}

Packet::Result GameDispatcher::Dispatch(uint32_t taskID, NetworkTask* task, GameUtils& utils)
{
    if (task == nullptr || taskID >= MaxSize || handlers[taskID] == nullptr) return Packet::Result::CALL_NULL_METHOD;
    if (task->pk.GetResult() != Packet::Result::Try) return task->pk.GetResult();

    AOITask* aoi = utils.aoiTaskPool->Acquire();
    if (aoi == nullptr) return Packet::Result::RESOURCE_FAMINE;
    aoi->sessionID = task->session->GetID();   
    return ((this)->*handlers[taskID])(task, aoi, utils);
}

Packet::Result GameDispatcher::LogIn(NetworkTask* task, AOITask* aoiResource, GameUtils& utils)
{   
    aoiResource->type = AOITask::Type::NewPlayer;




    utils.aoiPipe->Push(aoiResource->sessionID, aoiResource);
    return Packet::Result::Success;
}

Packet::Result GameDispatcher::Move(NetworkTask* task, AOITask* aoiResource, GameUtils& utils)
{
    aoiResource->type = AOITask::Type::Move;
    if (task->pk.ReadBytes(reinterpret_cast<BYTE*>(&aoiResource->data.pos), sizeof(Vector3Float)) == ERROR_CODE::SUCCESS)
        return Packet::Result::PACKET_DATA_POLLUTION;

    /*
    task->pk.ReadFloat(aoiResource->data.pos.x);
    task->pk.ReadFloat(aoiResource->data.pos.y);
    task->pk.ReadFloat(aoiResource->data.pos.z);
    */

    
    utils.aoiPipe->Push(aoiResource->sessionID, aoiResource);
    return Packet::Result::Success;
}