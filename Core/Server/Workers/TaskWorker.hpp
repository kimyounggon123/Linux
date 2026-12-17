#ifndef TASKWORKER_H
#define TASKWORKER_H

#include "../../Utils/Thread/ThreadPool.hpp"
#include "../NetworkTask.hpp"
#include "../CoreServices.hpp"
#include "../Dispatcher/INetworkTaskDispatcher.hpp"
#include "../DebugInformation.hpp"
// template <typename Task>
// class BaseTaskProcessWorker : public BasicThreadPoolElement
// {
//     void Work() override
//     {
//         BasicSession* session = nullptr;
//         PacketResult result;
//         Packet* pk = nullptr;
//         while(isRunning)
//         {
//             if (!PopTasks(32)) continue;
//             Dispatch();
//             tasks.clear();
//         }
//     }

//     virtual bool PopTasks(size_t chunkSize) = 0;
//     virtual void Dispatch() = 0;

// protected:
//     CoreServices services;
//     std::vector<Task> tasks;
// public:
//     BaseTaskProcessWorker(const CoreServices& services, uint32_t ID = 0): BasicThreadPoolElement(ID), services(services) {}
//     ~BaseTaskProcessWorker() {}
//     virtual bool Initialize() {return BasicThreadPoolElement::Initialize();}
// };


template <typename Utils>
class NetworkTaskProcessWorker : public Thread
{
    CoreServices services;
    std::vector<NetworkTask*> tasks;
    Utils utils;
    INetworkTaskDispatcher<Utils>& dispatcher;

    void Work() override
    {
        while(isRunning)
        {
            Dispatch();
        }
    }
protected:
    void Dispatch() 
    {
        if (!services.processPipePool->PopChunk(shardID, tasks, 32)) return;
        
        Packet::Result result = Packet::Result::Try;

        for (auto* task : tasks)
        {
            if (task == nullptr) 
            {
                continue;
            }
            task->EndRecvPoint();
            Packet& pk = task->pk;
            result = dispatcher.Dispatch(pk.GetTypeUINT(), task, utils); // 실제 패킷 로직 처리           
            task->pk.SetResult(result);  
            task->EndProcessPoint();
            if (task->nextStage == ElementStage::Send) // 일반적인 패킷 처리
            {
                services.sendPipePool->Push(shardID, task); // Send Pool로 전송
            }
            else
            {
                debug.IncreseError();
                services.taskPool->Release(task);
            }
        }
        tasks.clear();
    }

public:
    NetworkTaskProcessWorker(const CoreServices& services, const Utils& utils, 
        INetworkTaskDispatcher<Utils>& dispatcher,
        uint32_t ID = 0): 
        Thread(ID), services(services), utils(utils), dispatcher(dispatcher)
    {}
    ~NetworkTaskProcessWorker() {}
};




// class PacketProcessWorker : public BasicThreadPoolElement
// {
// private:
//     CoreServices& services;
//     std::vector<NetworkTask> elementList;
//     void Work() override;
// public:
//     PacketProcessWorker(CoreServices& services, uint32_t ID = 0):
//         BasicThreadPoolElement(ID),
//         services(services),
//         dispatcher(dispatcher) {}

//     ~PacketProcessWorker() {}
// };





#endif