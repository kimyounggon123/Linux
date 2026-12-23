#ifndef NETELEMENT_H
#define NETELEMENT_H

#include "Packet/Packet.hpp"
#include "Session/BasicSession.hpp"
#include "../Utils/Time/Frame.hpp"

enum class ElementStage : uint8_t
{
    Send,
    DropThis,
    LAST_DUMMY
};

struct NetworkTask
{
    static constexpr uint32_t typeCount = ChangeToUINT(Packet::Type::LAST_DUMMY);
    
    ElementStage nextStage;
    BasicSession* session;

    Packet pk;

    Timepoint recvDuration; // recv -> process start
    Timepoint processDuration; // process start -> end
    Timepoint sendDuration; // process end -> send
    Timepoint totalLatency; // recv -> send

    NetworkTask();
    NetworkTask(ElementStage stage, BasicSession* session, const Packet& pk);
    NetworkTask(const NetworkTask& other);

    ~NetworkTask();
    void StartTask(ElementStage stage, BasicSession* session);
    void GoToHere(const ElementStage& next);

    void StartRecvPoint();
    void EndRecvPoint();
    void EndProcessPoint();
    void EndSendPoint();

    double GetRecvLatency();
    double GetProcessLatency();
    double GetSendLatency();
    double GetTotalLatency();

    // Timepoint debugging
    const unsigned long GetRecvStart() const {return recvDuration.GetStart();}
    const unsigned long GetRecvEnd() const {return recvDuration.GetEnd();}
    const unsigned long GetSendStart() const {return sendDuration.GetStart();}
    const unsigned long GetSendEnd() const {return sendDuration.GetEnd();}
};

struct BroadcastTask
{
    std::vector<uint32_t> sessionIDList;
    //Packet* pk;  
    Packet pk;
    BroadcastTask()
    {}  
    BroadcastTask(const BroadcastTask& other)
    {
        for (auto it : other.sessionIDList)
        {
            sessionIDList.push_back(it);
        }
        this->pk.CopyOther(other.pk);
    }  
};

#endif