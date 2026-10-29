#include "NetworkTaskWorkerComponent.hpp"
NetworkTaskWorkerComponent::NetworkTaskWorkerComponent(uint32_t poolSize, size_t waitMsRequest, size_t waitMsResponse, size_t waitMsBroadcast): 
    taskPool(10, 1000), broadPool(100, 1000),
    requestPipePool(poolSize * 2, waitMsRequest), responsePipePool(poolSize, waitMsResponse), broadcastPool(poolSize, waitMsBroadcast)
{}
NetworkTaskWorkerComponent::~NetworkTaskWorkerComponent()
{
    Stop();
}

bool NetworkTaskWorkerComponent::Initialize()
{
    if (!taskPool.Initialize()) return false;
    if (!broadPool.Initialize()) return false;
    return true;
}

void NetworkTaskWorkerComponent::WashNetworkRequestPipe()
{
    NetworkTask* task = nullptr;   
    for (size_t i = 0; i < requestPipePool.GetPoolSize(); i++)
    {   
        if (!requestPipePool.Pop(i, task)) continue;
        taskPool.Release(task);
    }
}
void NetworkTaskWorkerComponent::WashNetworkResponsePipe()
{
    NetworkTask* task = nullptr;   
    for (size_t i = 0; i < responsePipePool.GetPoolSize(); i++)
    {   
        if (!responsePipePool.Pop(i, task)) continue;
        taskPool.Release(task);
    }
}
void NetworkTaskWorkerComponent::WashNetworkBroadcastPipe()
{
    BroadcastTask* task = nullptr;   
    for (size_t i = 0; i < broadcastPool.GetPoolSize(); i++)
    {   
        if (!broadcastPool.Pop(i, task)) continue;
        broadPool.Release(task);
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