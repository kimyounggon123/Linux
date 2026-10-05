#include "GameDispatcher.hpp"


bool GameDispatcher::Initialize()
{
    if (isInitialized) return false;
    
    EmplaceProcess(ChangeToUINT(Packet::Type::HelloNewClient), &GameDispatcher::LogIn);

    isInitialized = true;
    return true;
}

Packet::Result GameDispatcher::LogIn(NetworkTask* task, GameUtils& utils)
{
    AOITask* aoi = utils.aoiTaskPool->Acquire();
    if (aoi == nullptr) return Packet::Result::RESOURCE_FAMINE;

    aoi->sessionID = task->session->GetID();    
    aoi->type ;

    return Packet::Result::Success;
}
