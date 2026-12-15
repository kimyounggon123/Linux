#ifndef SESSIONMANAGERUDP_H
#define SESSIONMANAGERUDP_H

#include "../Manager/SessionManager.hpp"
#include "UDPSession.hpp"




using UDPSearcher = ThreadSafeMap<uint32_t, UDPSession*>;
class SessionManagerUDP : public SessionManager
{
    UDPSearcher udpMap; 
    void PendDeleteExtraProcess(BasicSession* session) override;
public:
    SessionManagerUDP(uint32_t timeout): SessionManager(true, timeout){}
    ~SessionManagerUDP(){}
    bool AddUDPSession(std::unique_ptr<UDPSession> session_ptr);
    UDPSession* FindUDP(const Endpoint& endpoint);
};


#endif