#include "AOITaskWorker.hpp"

void AOITaskWorker::Work()
{
    while (isRunning)
    {
        frame.FrameStart();

        ManagerWork();
        TaskWork();
        FrameWork();

        frame.FrameEnd();
        frame.WaitFix();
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
    roomManager.Update(frame.GetDelta());    
}