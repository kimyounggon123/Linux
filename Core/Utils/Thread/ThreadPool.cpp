#include "ThreadPool.hpp"

const bool DebugFlag = true;

// while loop method 
void BasicThreadPoolElement::WorkThread()
{
    Work();
}

void BasicThreadPoolElement::Start(const std::string& where)
{
    if (isRunning) return;
    workerThread = std::thread(&BasicThreadPoolElement::WorkThread, this);
    isRunning = true;
    //if (DebugFlag) printf("Start Thread %d [%s]\n", shardID, where.c_str());
}
void BasicThreadPoolElement::Stop(const std::string& where) 
{
    isRunning = false; 
    if (workerThread.joinable())
    {
        workerThread.join();
        //if (DebugFlag) printf("Delete Thread %d [%s]\n", shardID, where.c_str());
    } 
}
bool ThreadPool::AddElement(std::unique_ptr<BasicThreadPoolElement> worker)
{
    if (worker == nullptr) return false;
    pool.push_back(std::move(worker));
    return true;
}


void ThreadPool::Start(const std::string& where)
{
    for (auto it = pool.begin(); it != pool.end(); it++)
    {
        BasicThreadPoolElement* ptr = (*it).get();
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
        BasicThreadPoolElement* ptr = (*it).get();
        ptr->Stop(where);
    }
}