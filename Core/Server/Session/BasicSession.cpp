#include "BasicSession.hpp"

BasicSession::BasicSession(const ProtocolType& type, const ConnectState& state, const struct sockaddr_in& addr, bool heartbeatEnabled):
    protocolType(type), currConnectState(state), 
    ID(0), addr(addr),
    refCount(0),
    heartbeatEnabled(heartbeatEnabled),
    lastHeartbeatTime(std::chrono::steady_clock::now()),
    isPendingDelete(false), banCount(0)
{}

BasicSession::~BasicSession() {}   