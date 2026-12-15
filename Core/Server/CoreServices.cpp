#include "CoreServices.hpp"
void CoreServices::InsertServices(NetWorkPipePool* processPipePool, NetWorkPipePool* sendPipePool, BroadcastTaskPipePool* broadcastPipePool,
        NetworkTaskPool* taskPool, BroadcastTaskPool* broadPool, SessionManager* sessionManager, LogResources* logResources)
{
    this->processPipePool = processPipePool;
    this->sendPipePool = sendPipePool;
    this->broadcastPipePool = broadcastPipePool;
    this->taskPool = taskPool;
    this->broadPool = broadPool;
    this->sessionManager = sessionManager;
    this->logResources = logResources;
}