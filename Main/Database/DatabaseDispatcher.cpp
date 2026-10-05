#include "DatabaseDispatcher.hpp"


bool DatabaseDispatcher::Initialize()
{
    if (isInitialized) return false;
    EmplaceProcess(ChangeToUINT(Packet::Type::HelloNewClient), &DatabaseDispatcher::LogIn);
    isInitialized = true;
    return true;
}


Packet::Result DatabaseDispatcher::LogIn(NetworkTask* task, DatabaseUtils& utils)
{
    std::cout << "hello: " << task->session << std::endl;
    return Packet::Result::Success;
}
