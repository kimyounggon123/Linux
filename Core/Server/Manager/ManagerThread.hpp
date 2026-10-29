#ifndef MANAGERTHREAD_H
#define MANAGERTHREAD_H


#include <vector>
#include "IManager.hpp"
#include "../../Utils/Thread/ThreadPool.hpp"
class ManagerThread : public BasicThreadPoolElement
{
    std::vector<IManager*> managers;

    void Work() override;
public:
    ManagerThread();
    ~ManagerThread();
    bool AddManager(IManager* manager);
    void Clear();
};

#endif