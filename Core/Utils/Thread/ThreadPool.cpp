#include "ThreadPool.hpp"

const bool DebugFlag = true;

// while loop method 
void Thread::WorkThread()
{
    Work();
}

void Thread::Start(const std::string& where)
{
    if (isRunning) return;
    workerThread = std::thread(&Thread::WorkThread, this);
    isRunning = true;
    //if (DebugFlag) printf("Start Thread %d [%s]\n", shardID, where.c_str());
}
void Thread::Stop(const std::string& where) 
{
    isRunning = false; 
    if (workerThread.joinable())
    {
        workerThread.join();
        //if (DebugFlag) printf("Delete Thread %d [%s]\n", shardID, where.c_str());
    } 
}
bool ThreadPool::AddElement(std::unique_ptr<Thread> worker)
{
    if (worker == nullptr) return false;
    pool.push_back(std::move(worker));
    return true;
}


void ThreadPool::Start(const std::string& where)
{
    for (auto it = pool.begin(); it != pool.end(); it++)
    {
        Thread* ptr = (*it).get();
        if (ptr == nullptr) 
        {
            continue;
        }
        ptr->Start(where);
    }
}
void ThreadPool::Stop(const std::string& where)
{
    for (auto it = pool.begin(); it != pool.end(); it++)
    {
        Thread* ptr = (*it).get();
        ptr->Stop(where);
    }
}