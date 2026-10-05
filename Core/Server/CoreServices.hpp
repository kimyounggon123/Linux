#ifndef CORESERVICES_H
#define CORESERVICES_H

#include "../Utils/Containor/ThreadSafeContainor.hpp"
#include "Pool/TaskPool.hpp"
#include "Pool/PacketPool.hpp"
#include "Manager/SessionManager.hpp"


struct CoreServices
{
    NetWorkPipePool* processPipePool;
    NetWorkPipePool* sendPipePool;
    BroadcastTaskPipePool* broadcastPipePool;

    NetworkTaskPool* taskPool;
    BroadcastTaskPool* broadPool;
    SessionManager* sessionManager;

    CoreServices(): 
        processPipePool(nullptr), sendPipePool(nullptr), broadcastPipePool(nullptr),
        broadPool(nullptr),
        sessionManager(nullptr) {}

    CoreServices(NetWorkPipePool* processPipePool, NetWorkPipePool* sendPipePool, BroadcastTaskPipePool* broadcastPipePool,
        NetworkTaskPool* taskPool, BroadcastTaskPool* broadPool, SessionManager* sessionManager):
        processPipePool(processPipePool), sendPipePool(sendPipePool), broadcastPipePool(broadcastPipePool),
        taskPool(taskPool), broadPool(broadPool),
        sessionManager(sessionManager) 
    {}

    CoreServices(const CoreServices& other):
        processPipePool(other.processPipePool), sendPipePool(other.sendPipePool), broadcastPipePool(other.broadcastPipePool),
        taskPool(other.taskPool), broadPool(other.broadPool),
        sessionManager(other.sessionManager)  
    {}
};
#endif