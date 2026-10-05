#include "AOITaskWorker.hpp"

std::chrono::milliseconds AOITaskWorker::normalInterval = std::chrono::milliseconds(50);
void AOITaskWorker::Work()
{
    while (isRunning)
    {
        ManagerWork();
        TaskWork();
        FrameWork();
    }
}
void AOITaskWorker::ManagerWork()
{
    //LogTool::Log("AOI Manager Worker", "In Process");
    playerManager.CheckPlayersLifeTime();
    roomManager.DeleteQuitedPlayerInRoom(playerManager.GetQuitList());
    roomManager.DeleteEmptyRoom();
    playerManager.DeleteQuitedPlayer();
}

void AOITaskWorker::TaskWork()
{
    //LogTool::Log("AOI Task Worker", "In Process");
    if (!pipePool->PopChunk(shardID, tasks, 32)) return;
    Player* player = nullptr;
    Room* room = nullptr;
    for (auto* task: tasks)
    {
        if (task == nullptr) continue;
        player = playerManager.FindPlayer(task->playerID);
        room = player == nullptr ? nullptr : roomManager.FindRoom(player->GetRoomID());
        dict->Dispatch(ChangeToUINT(task->type), player, room, task, utils);
        taskPool->Release(task);
    }
    tasks.clear();
}

void AOITaskWorker::FrameWork()
{
    //LogTool::Log("AOI Frame Worker", "In Process");
    now = Clock::now();
    auto dt = now - previous;

    roomManager.Update(dt);    

    previous = now;
    nextTick += normalInterval;
    std::this_thread::sleep_until(nextTick); // 지금 시간이 nextTick이 될 때까지 sleep;
}