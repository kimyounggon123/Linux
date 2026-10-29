#ifndef NETELEMENT_H
#define NETELEMENT_H

#include "Packet/Packet.hpp"
#include "Session/BasicSession.hpp"
#include "../Utils/Debugger/Timepoint.hpp"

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

    Timepoint recvPoint; // recv -> process start
    Timepoint sendPoint; // process end -> send
    
    NetworkTask():
        nextStage(ElementStage::Send),
        session(nullptr)
    {
        if (session != nullptr) session->RefThis();
    }

    NetworkTask(ElementStage stage, BasicSession* session, const Packet& pk):
        nextStage(stage),
        session(session)
    {
        if (session != nullptr) session->RefThis();
        this->pk.CopyOther(pk);
    }

    NetworkTask(const NetworkTask& other):
        nextStage(other.nextStage),
        session(other.session)
    {
        if (session != nullptr) session->RefThis(); 
        this->pk.CopyOther(other.pk);  
    }

    ~NetworkTask() 
    {
        if (session != nullptr) session->ReleaseThisRef();
    }

    void StartTask(ElementStage stage, BasicSession* session)  { nextStage = stage; this->session = session; }
    void GoToHere(const ElementStage& next) {nextStage = next;}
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