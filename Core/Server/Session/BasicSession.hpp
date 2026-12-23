#ifndef BASICSESSION_H
#define BASICSESSION_H

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/epoll.h>

#include <vector>
#include <array>
#include <algorithm>
#include <unordered_map>
#include <atomic>
#include <memory>
#include <chrono>
#include <cstring>

enum class ConnectorType : uint8_t { Basic, Admin, OtherServer };
enum class ProtocolType : uint8_t {TCP, UDP, UNIX};
enum class ConnectState : uint8_t { NONE, CONNECT, PEND_DISCONNECT, HEART_STOP, DISCONNECT };

using TokenValue = uint32_t;
using Heartbeats = std::chrono::steady_clock::time_point;
class BasicSession
{
    static constexpr uint8_t MaxBanCount = 5;
    static constexpr uint32_t MaxDiffSequenceCount = 30;

    //ClientType clientType;
    ProtocolType protocolType;
    ConnectState currConnectState;

    uint32_t ID;

    std::atomic<uint16_t> refCount;
    
    // 하트비트 체크
    bool heartbeatEnabled; // 하트비트를 사용하는 일반 session들은 true
    //std::atomic<Heartbeats> lastHeartbeatTime;
    std::atomic<int64_t> lastHeartbeatTicks;
    // 삭제 플래그
    bool isPendingDelete; 
    std::atomic<uint8_t> banCount;

protected:
    sockaddr_in addr;

public:
    BasicSession(const ProtocolType& type, const ConnectState& state, const struct sockaddr_in& addr, bool heartbeatEnabled);
    BasicSession(const BasicSession&) = delete;
    BasicSession& operator=(const BasicSession&) = delete;
    virtual ~BasicSession();

    // Getter , Setter
    const uint32_t GetID() const;
    void SetID(const uint32_t& other);

    const sockaddr_in& GetAddr() const;
    void SetAddr(const sockaddr_in& addr);
    
    // Reference count 
    const uint16_t GetRefCount() const;
    void RefThis();
    void ReleaseThisRef();

    // heartbeats
    bool IsHeartbeatEnabled(); // heartbeats 사용 객체인가?
    void UpdateHeartbeat();
    const uint64_t GetHeartBeatTime() const;

    // delete pending
    const bool IsPendDelete() const;
    void PendDeleting();

    const ProtocolType GetProtocolType() const;
    const ConnectState GetConnectState() const;
    void SetConnectState(const ConnectState& changeThis);


    // ban
    bool IsBanned() const;
    void IncreaseBanCount();
}; 
#endif