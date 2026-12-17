#include "NetworkTask.hpp"


NetworkTask::NetworkTask(): nextStage(ElementStage::Send), session(nullptr)
{
    if (session != nullptr) session->RefThis();
}

NetworkTask::NetworkTask(ElementStage stage, BasicSession* session, const Packet& pk): nextStage(stage), session(session)
{
    if (session != nullptr) session->RefThis();
    this->pk.CopyOther(pk);
}

NetworkTask::NetworkTask(const NetworkTask& other): nextStage(other.nextStage), session(other.session)
{
    if (session != nullptr) session->RefThis(); 
    this->pk.CopyOther(other.pk);  
}

NetworkTask::~NetworkTask() 
{
    if (session != nullptr) session->ReleaseThisRef();
}

void NetworkTask::StartTask(ElementStage stage, BasicSession* session)  
{ 
    recvDuration.Reset();
    totalLatency.Reset();
    processDuration.Reset();
    sendDuration.Reset();
    
    nextStage = stage; this->session = session;
}
void NetworkTask::GoToHere(const ElementStage& next) {nextStage = next;}

void NetworkTask::StartRecvPoint()
{
    recvDuration.StartRecording();
    totalLatency.StartRecording();
}
void NetworkTask::EndRecvPoint()
{
    recvDuration.EndRecording();
    processDuration.StartRecording();
}
void NetworkTask::EndProcessPoint()
{
    processDuration.EndRecording();
    sendDuration.StartRecording();
}
void NetworkTask::EndSendPoint()
{
    sendDuration.EndRecording();
    totalLatency.EndRecording();
}

double NetworkTask::GetRecvLatency()
{
    return recvDuration.GetDurationMs().count();
}
double NetworkTask::GetProcessLatency()
{
    return processDuration.GetDurationMs().count();
}
double NetworkTask::GetSendLatency()
{
    return sendDuration.GetDurationMs().count();
}
double NetworkTask::GetTotalLatency()
{
    return totalLatency.GetDurationMs().count();
}