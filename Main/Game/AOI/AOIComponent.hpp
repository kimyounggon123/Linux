#ifndef AOICOMPONENT_H
#define AOICOMPONENT_H

#include "AOITaskWorker.hpp"

class AOIComponent
{
    uint32_t threadCount;
    ThreadPool threadPool;

    // AOI Worker에 넣을 구조
    AOITaskPool taskPool;
    AOITaskPipePool pipePool;
    AOIWorkDict dict;

    uint32_t playertimeout;
public:
    AOIComponent(uint32_t threadCount,  uint32_t playertimeout): 
        threadCount(threadCount), taskPool(9000, 100), pipePool(threadCount, 200), playertimeout(playertimeout)
    {}    
    ~AOIComponent() {}

    bool Initialize();

    void Start() {threadPool.Start("AOI Component");}
    void Stop() {threadPool.Stop("AOI Component");}

    AOITaskPool* GetTaskPool() {return &taskPool;}
    AOITaskPipePool* GetPipePool() {return &pipePool;}

};

#endif