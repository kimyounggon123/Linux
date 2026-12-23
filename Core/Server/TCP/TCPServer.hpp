#ifndef TCPSERVER_H
#define TCPSERVER_H


#include "../BaseServer.hpp"
#include "TCPSession.hpp"

class TCPServer : public BaseServer
{
protected:
    class SessionReader : public Thread
    {
        EPOLL_DATA_REUSEPORT* epoll_data;
        
        bool& isRecvGateClose;
        
        // while loop method    
        void Work() override;
        bool ReadLogic(TCPSession* session);
        void MakeSession();
        void DeleteSession(TCPSession* session);
        bool DeserializeBuffer(TCPSession* session);
        NetworkTask* MakePacketFromBuffer(RecvBuffer& buffer);
        CoreServices& services;

    public:
        SessionReader(uint32_t ID, EPOLL_DATA_REUSEPORT* got_epoll, CoreServices& services, bool& isRecvGateClose):
            Thread(ID),
            epoll_data(got_epoll), services(services), 
            isRecvGateClose(isRecvGateClose)
        {}
        ~SessionReader() {}
    };

    class SessionWriter : public Thread
    {
        EPOLL_DATA_REUSEPORT* epoll_data;
        std::vector<NetworkTask*> taskList;

        void Work() override; 
        CoreServices& services;
        
        LatencyStates* latency;
    public:
        SessionWriter(uint32_t ID, EPOLL_DATA_REUSEPORT* got_epoll,  CoreServices& services, LatencyStates* latency): 
            Thread(ID),
            epoll_data(got_epoll), services(services), latency(latency)
        {}
        ~SessionWriter() {}
    };

    class Broadcaster : public Thread
    {
        EPOLL_DATA_REUSEPORT* epoll_data;

        SendBuffer broadcastBuffer;
        std::vector<BroadcastTask*> broadcastList;

        void Work() override; 

    protected:
        CoreServices& services;
    public:
        Broadcaster(uint32_t ID, EPOLL_DATA_REUSEPORT* got_epoll,  CoreServices& services): 
            Thread(ID),
            epoll_data(got_epoll), services(services)
        {}
        ~Broadcaster() {}
    };



    //CoreDispatcher dispatcher;

    bool MakeSessionWorkers() override;
    // bool MakeTaskWorkers() override {return true;}
public:
    TCPServer(int domain, bool primateServerFlag, uint16_t port, uint32_t threadPoolCount, bool useHeartbeats, uint32_t timeOutMs): 
        BaseServer(domain, ProtocolType::TCP, primateServerFlag, port, threadPoolCount, useHeartbeats, timeOutMs) {}
    ~TCPServer() {}
};

#endif

/*
    기존 구조: 기능을 스레드 풀로 분리함
    현재 구조: 파이프라인을 스레드 풀로 분리함.
*/
