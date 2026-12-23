#include "BasicSession.hpp"

BasicSession::BasicSession(const ProtocolType& type, const ConnectState& state, const struct sockaddr_in& addr, bool heartbeatEnabled):
    protocolType(type), currConnectState(state), 
    ID(0), addr(addr),
    refCount(0),
    heartbeatEnabled(heartbeatEnabled),
    lastHeartbeatTicks(0),
    //lastHeartbeatTime(std::chrono::steady_clock::now()),
    isPendingDelete(false), banCount(0)
{
    UpdateHeartbeat();
}

BasicSession::~BasicSession() {}   


const uint32_t BasicSession::GetID() const {return ID;}
void BasicSession::SetID(const uint32_t& other) {ID = other;} 

const sockaddr_in& BasicSession::GetAddr() const {return addr;}
void BasicSession::SetAddr(const sockaddr_in& addr) {this->addr = addr;}
    
// Reference count 
const uint16_t BasicSession::GetRefCount() const {return refCount.load();}
void BasicSession::RefThis() {refCount.fetch_add(1);}
void BasicSession::ReleaseThisRef() {refCount.fetch_add(-1);} 

// heartbeats
bool BasicSession::IsHeartbeatEnabled() {return heartbeatEnabled;} // heartbeats 사용 객체인가?
void BasicSession::UpdateHeartbeat() 
{ 
    const Heartbeats nowBeats = std::chrono::steady_clock::now();
    lastHeartbeatTicks.store(nowBeats.time_since_epoch().count(), std::memory_order_release);
}
const uint64_t BasicSession::GetHeartBeatTime() const 
{
    return lastHeartbeatTicks.load(std::memory_order_acquire);
}

// delete pending
const bool BasicSession::IsPendDelete() const {return isPendingDelete;}
void BasicSession::PendDeleting() {isPendingDelete = true;}

const ProtocolType BasicSession::GetProtocolType() const {return protocolType;}
const ConnectState BasicSession::GetConnectState() const {return currConnectState;}
void BasicSession::SetConnectState(const ConnectState& changeThis) {currConnectState = changeThis;}


// ban
bool BasicSession::IsBanned() const {return banCount.load() == MaxBanCount;}
void BasicSession::IncreaseBanCount() 
{
    if (IsBanned()) return;
    banCount.fetch_add(1);
}