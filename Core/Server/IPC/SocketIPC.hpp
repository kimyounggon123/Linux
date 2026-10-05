#ifndef SOCKETIPC_H
#define SOCKETIPC_H

#include "../Session/BasicSession.hpp"
#include "../../Utils/Containor/ThreadSafeContainor.hpp"
#include "../../Utils/Thread/ThreadPool.hpp"
#include "../CoreServices.hpp"

class SocketIPC
{
protected:
    int domain;

    ProtocolType protocol;
    uint16_t port;
    int sock;
    sockaddr_in serverAddr;  

    uint32_t threadCount;
    ThreadPool recvPool;
    ThreadPool sendPool;
    NetWorkPipePool* requestPool;
    NetWorkPipePool* responsePool;

    NetworkTaskPool* taskPool;

    
public:
    SocketIPC(int domain, ProtocolType protocol, uint16_t port,
        uint32_t threadCount, NetWorkPipePool* requestPool, NetWorkPipePool* responsePool, NetworkTaskPool* taskPool): 
        domain(domain), protocol(protocol), port(port), sock(-1), serverAddr{},
        threadCount(threadCount), requestPool(requestPool), responsePool(responsePool), taskPool(taskPool) {}
    
    SocketIPC(const SocketIPC&) = delete;
    SocketIPC& operator=(const SocketIPC&) = delete;

    virtual ~SocketIPC()
    {
        Stop();
    }

    bool MakeSocket(const char* addr);    
    virtual bool MakeWorkers() = 0; 
    void Start();
    void Stop();
};


class TCP_IPC : public SocketIPC
{
    class Recver : public BasicThreadPoolElement
    {
        int& sock;
        NetworkTaskPool* taskPool;
        NetWorkPipePool* responsePool;
        RecvBuffer buffer;
        void Work() override;
        void MakePacketFromBuffer();
    public:
        Recver(uint32_t shardID, int& sock, NetWorkPipePool* responsePool, NetworkTaskPool* taskPool): 
            BasicThreadPoolElement(shardID),
            sock(sock), responsePool(responsePool), taskPool(taskPool)
        {}
    };
    class Sender : public BasicThreadPoolElement
    {
        int& sock;
        std::vector<NetworkTask*> tasks;
        NetworkTaskPool* taskPool;
        NetWorkPipePool* requestPool;
        SendBuffer buffer;
        void Work() override;
    public:
        Sender(uint32_t shardID, int& sock, NetWorkPipePool* requestPool, NetworkTaskPool* taskPool): 
            BasicThreadPoolElement(shardID),
            sock(sock), requestPool(requestPool), taskPool(taskPool)
        {}
    };

public:
    TCP_IPC(int domain, uint16_t port,
        uint32_t threadCount, NetWorkPipePool* requestPool, NetWorkPipePool* responsePool, NetworkTaskPool* taskPool):
        SocketIPC(domain, ProtocolType::TCP, port, threadCount, requestPool, responsePool, taskPool) {}

    bool MakeWorkers() override;
};


#endif