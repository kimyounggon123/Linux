#ifndef AOITASKWORKER_H
#define AOITASKWORKER_H

#include "../../../Core/Utils/Thread/ThreadPool.hpp"
#include "AOIWorkDict.hpp"

class AOITaskWorker : public Thread
{   
    PlayerManager playerManager;
    RoomManager roomManager;
    void ManagerWork();

    std::vector<AOITask*> tasks;
    AOITaskPool* taskPool;
    AOITaskPipePool* pipePool;
    AOIWorkDict* dict;
    AOIWorkDictUtils utils;
    void TaskWork();    

    Frame frame;
    void FrameWork();
    void Work() override;

public:
    AOITaskWorker(uint32_t shardID, AOITaskPool* taskPool, AOITaskPipePool* pipePool, AOIWorkDict* dict, uint32_t timeout):
        Thread(shardID),
        playerManager(shardID, timeout), roomManager(shardID), 
        taskPool(taskPool), pipePool(pipePool), dict(dict), 
        utils{&playerManager, &roomManager, taskPool, pipePool},
        frame(60)
        {}
    ~AOITaskWorker() {}


    // PlayerManager* GetPlayerManager() {return &playerManager;}
    // RoomManager* GetRoomManager() {return &roomManager;}
};

#endif