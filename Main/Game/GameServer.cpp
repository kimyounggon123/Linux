#include "GameServer.hpp"


bool GameServer::MakeTaskWorkers() 
{
    if (!dispatcher.Initialize()) return false;
    if (!aoiComponent.Initialize()) return false;
    std::unique_ptr<GameTaskWorker> worker = nullptr;
    for (uint32_t i = 0; i < threadPoolCount * 2; i++)
    {
        worker = std::make_unique<GameTaskWorker>(services, utils, dispatcher,  i);
        if (worker == nullptr || worker->Initialize() == false) return false;
        taskWorkerComponent.InsertProcessWorker(std::move(worker));   
    }    
    return true;
}


void GameServer::Start()
{
    aoiComponent.Start();
    UDPServer::Start();
}
void GameServer::Stop() 
{
    UDPServer::Stop();
    aoiComponent.Stop();
}