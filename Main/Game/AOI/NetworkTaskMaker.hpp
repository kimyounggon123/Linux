#ifndef NETWORKTASKMAKER_H
#define NETWORKTASKMAKER_H


#include "../../../Core/Server/Pool/TaskPool.hpp"


class NetworkTaskMaker
{
public:
    enum class Type {NetworkTask, Broadcast};

private:
    NetworkTaskPool* netTaskPool;
    NetWorkPipePool* netTaskPipePool;

    BroadcastTaskPool* broadcastPool;
    BroadcastTaskPipePool* broadPipePool;
public:
    NetworkTaskMaker(NetworkTaskPool* netTaskPool, BroadcastTaskPool* broadcastPool):
        netTaskPool(netTaskPool), broadcastPool(broadcastPool) 
    {}
    ~NetworkTaskMaker(){}

    NetworkTask* GetNetworkTask() const {return netTaskPool->Acquire();}
    BroadcastTask* GetBroadcastTask() const {return broadcastPool->Acquire();}
    bool Send(uint32_t shardID, NetworkTask* task) const {return netTaskPipePool->Push(shardID, task);}
    bool Send(uint32_t shardID, BroadcastTask* task) const {return broadPipePool->Push(shardID, task);}
};



#endif

