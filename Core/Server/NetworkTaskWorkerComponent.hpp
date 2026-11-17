#ifndef NETWORKTASKWORKERCOMPONENT_H
#define NETWORKTASKWORKERCOMPONENT_H

#include "../Utils/Thread/ThreadPool.hpp"
#include "../Utils/Containor/ThreadSafeContainor.hpp"
#include "Workers/TaskWorker.hpp"
#include "CoreServices.hpp"

class NetworkTaskWorkerComponent 
{
    NetworkTaskPool taskPool;
    BroadcastTaskPool broadTaskPool;

    ThreadPool processPool;
    NetWorkPipePool requestPipePool;
    NetWorkPipePool responsePipePool;
    BroadcastTaskPipePool broadcastPool; // 따로 Task Pool이 있음.
public:
    NetworkTaskWorkerComponent(
        uint32_t poolSize, size_t waitMsRequest, size_t waitMsResponse, size_t waitMsBroadcast);
    ~NetworkTaskWorkerComponent();

    bool InsertProcessWorker(std::unique_ptr<Thread> worker) { return processPool.AddElement(std::move(worker)); }
    
    bool Initialize();

    // Start Thread Process
    void Start() {processPool.Start("Task Worker");}
    void Stop() { processPool.Stop("Task Worker"); }

    NetworkTaskPool* GetNetworkTaskPool() { return &taskPool;}
    BroadcastTaskPool* GetBroadcastTaskPool() {return &broadTaskPool;}

    NetWorkPipePool* GetRequestPipePool() {return &requestPipePool;}
    NetWorkPipePool* GetResponsePipePool() {return &responsePipePool;}
    BroadcastTaskPipePool* GetBroadcastPipePool() {return &broadcastPool;}

    void WashNetworkRequestPipe();
    void WashNetworkResponsePipe();
    void WashNetworkBroadcastPipe();

    void WashNetworkPipes();
    void WashAllPipe();

    const size_t GetThreadCount() const {return processPool.Size();}
    const size_t GetTaskCount() {return taskPool.GetPoolCapacity();}
    const size_t GetBroadcastTaskCount() {return broadTaskPool.GetPoolCapacity();}
};  

#endif