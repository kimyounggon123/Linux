#ifndef CORESERVICES_H
#define CORESERVICES_H

#include "../Utils/Containor/ThreadSafeContainor.hpp"
#include "Pool/TaskPool.hpp"
#include "Pool/PacketPool.hpp"
#include "Manager/SessionManager.hpp"
#include "UI/ServerUI.hpp"

struct CoreServices
{
    NetWorkPipePool* processPipePool;
    NetWorkPipePool* sendPipePool;
    BroadcastTaskPipePool* broadcastPipePool;

    NetworkTaskPool* taskPool;
    BroadcastTaskPool* broadPool;
    SessionManager* sessionManager;
    LogResources* logResources;

    CoreServices(): 
        processPipePool(nullptr), sendPipePool(nullptr), broadcastPipePool(nullptr),
        taskPool(nullptr),
        broadPool(nullptr),
        sessionManager(nullptr), logResources(nullptr)
        {}

    CoreServices(NetWorkPipePool* processPipePool, NetWorkPipePool* sendPipePool, BroadcastTaskPipePool* broadcastPipePool,
        NetworkTaskPool* taskPool, BroadcastTaskPool* broadPool, SessionManager* sessionManager,
            LogResources* logResources = nullptr):
        processPipePool(processPipePool), sendPipePool(sendPipePool), broadcastPipePool(broadcastPipePool),
        taskPool(taskPool), broadPool(broadPool),
        sessionManager(sessionManager), logResources(logResources)
    {}

    CoreServices(const CoreServices& other):
        processPipePool(other.processPipePool), sendPipePool(other.sendPipePool), broadcastPipePool(other.broadcastPipePool),
        taskPool(other.taskPool), broadPool(other.broadPool),
        sessionManager(other.sessionManager), logResources(other.logResources)
    {}
    
    void InsertServices(NetWorkPipePool* processPipePool, NetWorkPipePool* sendPipePool, BroadcastTaskPipePool* broadcastPipePool,
        NetworkTaskPool* taskPool, BroadcastTaskPool* broadPool, SessionManager* sessionManager, LogResources* logResources);

    void PushLog(const LogData& log);
};
#endif