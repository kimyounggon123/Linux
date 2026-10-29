#include "ManagerThread.hpp"


ManagerThread::ManagerThread() : BasicThreadPoolElement(0) {}
ManagerThread::~ManagerThread()
{
    managers.clear();
    //std::cout << "Manager Thread" << std::endl;
}
bool ManagerThread::AddManager(IManager* manager)
{
    if (manager == nullptr) return false;
    managers.push_back(manager);
    return true;
}
void ManagerThread::Clear() {managers.clear();}


void ManagerThread::Work()
{
    while(isRunning)
    {
        for (auto* manager : managers)
        {
            manager->Process();
        }
        ThreadUtil::SleepMs(1000);
    }
}