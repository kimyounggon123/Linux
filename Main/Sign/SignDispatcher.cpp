#include "SignDispatcher.hpp"

SignDispatcher::SignDispatcher(): INetworkTaskDispatcher()
{
    handlers.fill(&SignDispatcher::ERROR_METHOD);
}
SignDispatcher::~SignDispatcher(){}

Packet::Result SignDispatcher::Dispatch(uint32_t taskID, NetworkTask* task, SignUtils& utils)
{
    if (task == nullptr || taskID >= MaxSize || handlers[taskID] == nullptr) return Packet::Result::CALL_NULL_METHOD;
    if (task->pk.GetResult() != Packet::Result::Try) return task->pk.GetResult();    
    return ((this)->*handlers[taskID])(task, utils);
}

bool SignDispatcher::EmplaceProcess(uint32_t ID, Handler handler)
{
    if (ID >= MaxSize) return false;
    handlers[ID] = handler;
    return true;
}

bool SignDispatcher::Initialize()
{
    if (isInitialized) return false;

    if (!EmplaceProcess(ChangeToUINT(Packet::Type::HelloNewClient), &SignDispatcher::LogIn)) return false;
    if (!EmplaceProcess(ChangeToUINT(Packet::Type::Test), &SignDispatcher::Test)) return false;
    
    isInitialized = true;
    return true;
}
Packet::Result SignDispatcher::ERROR_METHOD(NetworkTask* task, SignUtils& utils)
{
    debug.IncreseError();
    utils.logResources->PushLog(ChangeToUCHAR(SenderCode::System), "Call Null Method.", task->session->GetID());
    return Packet::Result::CALL_NULL_METHOD;
}
Packet::Result SignDispatcher::Test(NetworkTask* task, SignUtils& utils)
{
    int result = -1;
    ERROR_CODE err = task->pk.ReadInt32(result);
    if (!err) return Packet::Result::PACKET_DATA_POLLUTION;
    //std::string log = "pk size: " + std::to_string(task->pk.GetSerializedSize()) + " Data: " + ToString(result); 
    //utils.logResources->PushLog(ChangeToUCHAR(SenderCode::System), log, task->session->GetID());
    return Packet::Result::Success;
}

Packet::Result SignDispatcher::LogIn(NetworkTask* task, SignUtils& utils)
{
    // NetworkTask toSendDB = task;
    // toSendDB.pk = utils.pkPool->Acquire();
    // if (toSendDB.pk == nullptr) return PacketResult::RESOURCE_FAMINE;
    // toSendDB.pk->CopyOther(task.pk);
    // utils.toSendDB->Push(task.session->GetID(), std::move(toSendDB));
    return Packet::Result::Success;
}   