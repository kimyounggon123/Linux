#include "NetworkTaskWorkerComponent.hpp"
NetworkTaskWorkerComponent::NetworkTaskWorkerComponent(uint32_t poolSize, size_t waitMsRequest, size_t waitMsResponse, size_t waitMsBroadcast): 
    taskPool(9000, 1000), broadTaskPool(1000, 1000),
    requestPipePool(poolSize * 2, waitMsRequest), responsePipePool(poolSize, waitMsResponse), broadcastPool(poolSize, waitMsBroadcast)
{}
NetworkTaskWorkerComponent::~NetworkTaskWorkerComponent()
{
    Stop();
}

bool NetworkTaskWorkerComponent::Initialize()
{
    if (!taskPool.Initialize()) return false;
    if (!broadTaskPool.Initialize()) return false;
    return true;
}

void NetworkTaskWorkerComponent::WashNetworkRequestPipe()
{
    std::vector<NetworkTask*> tasks; 
    for (size_t i = 0; i < requestPipePool.GetPoolSize(); i++)
    {   
        if (!requestPipePool.PopChunk(i, tasks, 9000)) continue;
        for (auto* task: tasks)
        {
            taskPool.Release(task);
        }
    }
}
void NetworkTaskWorkerComponent::WashNetworkResponsePipe()
{
    std::vector<NetworkTask*> tasks; 
    for (size_t i = 0; i < responsePipePool.GetPoolSize(); i++)
    {   
        if (!responsePipePool.PopChunk(i, tasks, 9000)) continue;
        for (auto* task: tasks)
        {
            taskPool.Release(task);
        }
    }
}
void NetworkTaskWorkerComponent::WashNetworkBroadcastPipe()
{
    BroadcastTask* task = nullptr;   
    for (size_t i = 0; i < broadcastPool.GetPoolSize(); i++)
    {   
        if (!broadcastPool.Pop(i, task)) continue;
        broadTaskPool.Release(task, true);
    }
}

void NetworkTaskWorkerComponent::WashNetworkPipes()
{
    WashNetworkRequestPipe();
    WashNetworkResponsePipe();
}
void NetworkTaskWorkerComponent::WashAllPipe()
{
    WashNetworkPipes();
    WashNetworkBroadcastPipe();
}