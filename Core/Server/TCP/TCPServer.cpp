#include "TCPServer.hpp"


void TCPServer::SessionReader::Work()
{
    //auto start = Clock::now();
    //auto end = Clock::now();
    //std::cout << "Worker Thread [" << std::this_thread::get_id() << "] Start!" << std::endl;

    //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Start Thread" , shardID + 1);
    while (isRunning)
    {
        if (isRecvGateClose == true)
        {
            ThreadUtil::SleepMs(ThreadUtil::Sec);
            continue;
        }

        // event_count = 데이터를 보낸 사람 수
        
        //start = Clock::now();
        int event_count = epoll_wait(epoll_data->epfd, epoll_data->events, MAX_EVENTS, ThreadUtil::MilliSec);
        if (event_count == 0) 
        {
            //std::cout << "cannot found session in reader" << std::endl;
            continue;
        }
        if (event_count == -1) break;
        g_threadInfo.IncreaseEventCount();
        //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Events: " + ToString(event_count) , shardID + 1);
        for (int i = 0; i < event_count; i++)
        {
            int current_data_fd = epoll_data->events[i].data.fd;
            
            // [Case 1] 서버 소켓에 이벤트 발생 = 새로운 클라이언트 접속
            if (current_data_fd == epoll_data->sock)
            {   
                MakeSession();
                continue;
            }

            // [Case 2] 클라이언트 소켓에 이벤트 발생 = 데이터 수신 또는 연결 종료 
            //  read - deserialize - process - serialize - write
            // deserialize 부분에서 여러 패킷을 받을 수 있으므로 이를 고려하면서 처리해야 함.
            else 
            {
                TCPSession* session = static_cast<TCPSession*>(epoll_data->events[i].data.ptr);
                if (session == nullptr) 
                {
                    services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Session Error");
                    continue;
                }

                if (session->IsBanned())
                {
                    DeleteSession(session);
                    continue;
                }
                if (session->IsPendDelete()) continue;
                // 1. ET Style
                if (epoll_data->ET_style == true)
                {
                    while (true)
                    {
                        if (!ReadLogic(session)) break;
                    }
                }
                else
                {
                    // 2. LT Style
                    ReadLogic(session);
                }       
            }
        }
        //end = Clock::now();
        //const auto elapsedMs = std::chrono::duration<double, std::milli>(end - start);
        //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Loop duration: " + ToString(elapsedMs.count(), 5), shardID);

    }
    //std::cout << "Close this server thread. "<< shardID << std::endl;
}

bool TCPServer::SessionReader::ReadLogic(TCPSession* session)
{
    //LogTool::Log("Reader Work", "start");
    bool retval = true;
    RecvBuffer& buffer = session->GetRecvBuffer();
    if (buffer.GetVoidSpace() < Packet::MAX_SIZE) return false;

    int str_len = read(session->GetSocket(), buffer.GetBufferToRead(), buffer.GetVoidSpace());
    if (str_len > 0)
    {
        session->UpdateHeartbeat();
        buffer.OnWrite(str_len);
        //int recvbufLen = buffer.GetCurrDataSize();
        //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Make Packet", session->GetID());
        retval = DeserializeBuffer(session);
    }

    // 연결 종료 요청
    else if (str_len == 0) 
    { 
        //std::cout << "errno: " << errno << "(buffer space)" << buffer.GetVoidSpace() << std::endl;
        if (buffer.GetVoidSpace() != 0)  // client close her exe
        {
            //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Delete Client buffer is 0", session->GetID());
            DeleteSession(session);
        }
        else session->IncreaseBanCount(); // session buffer is full
        retval = false;
    }

    else
    {
        // str_len == -1
        const int err = errno;
        if (err == EAGAIN || err == EWOULDBLOCK)
        {

        }
        else if (err == EINTR)
        {
            //if (session->GetID() > 90) services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "EINTR", session->GetID());
            // 시그널로 인해 시스템 호출이 중단됨
        }
        else 
        {
            std::cerr << "read failed: errno=" << err << ", " << strerror(err) << '\n';
            DeleteSession(session);
        }
        retval = false;
    }

    return retval;
}

void TCPServer::SessionReader::MakeSession()
{
    struct sockaddr_in clnt_addr;
    socklen_t addr_sz = sizeof(clnt_addr);

    int clnt_sock = accept4(
        epoll_data->sock,
        (sockaddr*)&clnt_addr,
        &addr_sz,
        SOCK_NONBLOCK
    );
    if (clnt_sock == -1) // 예외
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK) // 더 받을 연결 없음
        {
            //std::cout << "EAGAIN || EWOULDBLOCK" << std::endl;
            return; 
        }
        if (errno == EINTR) 
        {
            //std::cout << "EINTR" << std::endl;
            return; // 또는 accept 다시 시도
        } 
        std::cerr << "accept4 error: "
                << strerror(errno)
                << " (" << errno << ")\n";
        return;
    } 

    // int socket_fd, const ProtocolType& type, const ConnectState& state, const struct sockaddr_in& addr
    auto new_session = std::make_unique<TCPSession>(clnt_sock, ProtocolType::TCP, ConnectState::CONNECT, clnt_addr, true);
    TCPSession* session_ptr = new_session.get();

    services.sessionManager->AddSessionInBasicMap(std::move(new_session));    
    session_ptr->RefThis();

    // 3. epoll 등록 구조체 설정
    struct epoll_event ev; // 루프 공용 'event' 대신 지역변수 'ev'를 쓰는 게 안전합니다.
    ev.events = session_ptr->GetEPOLLEvents(); // 내부에서 초기화된 EPOLLIN (즉, 32)    
    ev.data.ptr = session_ptr;
    if (epoll_ctl(epoll_data->epfd, EPOLL_CTL_ADD, clnt_sock, &ev) == -1)
    {
        std::string msg = "epoll_ctl " + ToString(session_ptr->GetID());
        perror(msg.c_str());
        session_ptr->ReleaseThisRef();
        services.sessionManager->PendDelete(session_ptr);
        return;
    }
    //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "New Client", session_ptr->GetID());
    //std::cout << "New client connected(socket_id): " << clnt_sock <<  std::endl;
}

void TCPServer::SessionReader::DeleteSession(TCPSession* session)
{
    //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Delete Client", session->GetID());
    epoll_ctl(epoll_data->epfd, EPOLL_CTL_DEL, session->GetSocket(), NULL);
    //std::cout << "Client disconnected: " << session->GetSocket() << std::endl;
    session->ReleaseThisRef(); // 해당 서버가 이제 참조를 그만 둠.
    services.sessionManager->PendDelete(session);
}

NetworkTask* TCPServer::SessionReader::MakePacketFromBuffer(RecvBuffer& buffer)
{
    NetworkTask* task = services.taskPool->Acquire();
    if (task == nullptr) 
    {
        services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Task pool is empty");
        return nullptr;
    }
    task->StartRecvPoint();

    // 현재 버퍼에 남아있는 데이터의 총 크기 계산
    // 2. 역직렬화 시도
    Packet& pk = task->pk;
    pk.ClearBuffer();
    int rcvLen = buffer.GetCurrDataSize();
    ERROR_CODE code = pk.Deserialize(buffer.GetReadPtr(), rcvLen);

    // 3. 역직렬화 실패 처리
    if (code != ERROR_CODE::SUCCESS) // 또는 !code (SUCCESS가 0인 경우)
    {
        std::cout << "Deserialize fail" << std::endl;
        if (code == ERROR_CODE::NEED_EXTRA_DATA)
        {
            std::cout << "NEED_EXTRA_DATA" << std::endl;
            // 데이터가 더 필요하므로, 남은 데이터를 버퍼 앞쪽으로 당기고 다음 recv를 기다림
            buffer.MoveDataFront();
        }
        else
        {
            std::cout << "ERROR: " << static_cast<uint32_t>(code) <<  std::endl;
            // 그 외의 치명적인 에러 (패킷 변조, 잘못된 헤더 등) -> 세션 종료 등의 처리 필요
            // Logger::Log("Invalid Packet Error");
            buffer.Clear();
        }

        services.taskPool->Release(task);
        services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Deserialize Fail");
        return nullptr;
    }

    else
    {
        // 4. 성공 시 패킷 크기만큼 읽기 포인터(read_pos) 전진
        //int PK_LENGTH = pk.GetSerializedSize();
        buffer.OnRead(pk.GetSerializedSize());
        
        //std::string recved = "Recved: " + std::to_string(PK_LENGTH);
        //services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), recved);
    }
    return task;
}

bool TCPServer::SessionReader::DeserializeBuffer(TCPSession* session)
{    
    if (session == nullptr) return false;
    RecvBuffer& buffer = session->GetRecvBuffer();
    NetworkTask* task = nullptr;

    while (!buffer.IsEmpty())
    {
        task = MakePacketFromBuffer(buffer);
        if (task == nullptr) return false;

        task->StartTask(ElementStage::Send, session);
        services.processPipePool->Push(session->GetID(), task); 
    }  

    return true;
}

void TCPServer::SessionWriter::Work() 
{
    while (isRunning)
    {
        if (!services.sendPipePool->PopChunk(shardID, taskList, MAX_SEND_COUNT)) 
        {
            continue;
        }

        // 패킷 꺼내오기
        for (auto it = taskList.begin(); it != taskList.end();)
        {
            NetworkTask* task = *it;
            if (task == nullptr) 
            {
                continue;
            }
            TCPSession* session = dynamic_cast<TCPSession*>(task->session);
            Packet& pk = task->pk;
            SendBuffer& buffer = session->GetSendBuffer();
            if (session == nullptr) 
            {
                services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Session is null.");
                services.taskPool->Release(task, true);
                continue;
            }

            bool expected = false;
            if (buffer.IsSending().compare_exchange_strong(expected, true, std::memory_order_acquire)) 
            {
                // 버퍼 전송이 가능한 경우
                // ERROR_CODE err = pk.Serialize(buffer.GetVector());
                if (pk.Serialize(buffer.GetVector()) != ERROR_CODE::SUCCESS) 
                {
                    services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "Serialize Fail");
                    services.taskPool->Release(task, true);
                    continue;
                }    

                int retval = write(session->GetSocket(), buffer.GetBufferToSend(), buffer.Size());

                if (retval > 0)
                {
                    if (static_cast<size_t>(retval) == buffer.Size())
                    {
                        buffer.IsSending().store(false, std::memory_order_release);
                        buffer.Clear();
                    }
                    else
                    {
                        buffer.PushFrontRange(retval);
                    }
                }   
                    
                task->EndSendPoint();
                if (task->GetTotalLatency() > 2000.0) 
                {
                    // start_tp, end_tp가 각각 몇 초인지 비교
                    auto recvL    = task->GetRecvLatency();
                    auto processL = task->GetProcessLatency();
                    auto sendL    = task->GetSendLatency(); // send에서 엄청나게 밀림
                    auto totalL   = task->GetTotalLatency();
                    std::string temp = "Latencies: " + ToString(recvL, 2) + '/'  + ToString(processL, 2) + '/'  + ToString(sendL, 2) + '/'  + ToString(totalL, 2);
                    services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), temp, session->GetID());

                    // unsigned long recvStart = task->GetRecvStart();
                    // unsigned long recvEnd = task->GetRecvEnd();
                    // unsigned long sendStart = task->GetSendStart();
                    // unsigned long sendEnd = task->GetSendEnd();
                    // std::string temp = "Recv / Send: " + ToString(recvStart) + '/'  + ToString(recvEnd) + '/'  + ToString(sendStart) + '/'  + ToString(sendEnd);
                    // services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), temp, session->GetID());
                }
                latency->Add(task->GetTotalLatency());
                services.taskPool->Release(task, true);
                it++;
            } 
            else 
            {
                services.logResources->PushLog(ChangeToUCHAR(SenderCode::Server), "return to pipe", session->GetID());
                // 현재 전송 중일 때
                services.sendPipePool->Push(shardID, task);
                it = taskList.erase(it);
            }
        }
        taskList.clear(); // 기존 pkList는 반드시 비우기.
    }
}

void TCPServer::Broadcaster::Work()
{
    while (isRunning)
    {
        if (!services.broadcastPipePool->PopChunk(shardID, broadcastList, MAX_SEND_COUNT)) 
        {
            continue;
        }    

        BasicSession* base = nullptr;
        TCPSession* tcpSession = nullptr;
        for (auto* broadcastTask : broadcastList)
        {
            if (broadcastTask == nullptr) continue;

            // serialize
            Packet& pk = broadcastTask->pk;
            if (pk.Serialize(broadcastBuffer.GetVector()) != ERROR_CODE::SUCCESS) 
            {
                services.broadPool->Release(broadcastTask);
                continue;
            }
            // 리스트에 있는 세션들에게 전송
            for (uint32_t sessionID : broadcastTask->sessionIDList)
            {
                base = services.sessionManager->FindSession(sessionID);
                if (base == nullptr || base->GetProtocolType() != ProtocolType::TCP) continue;
                auto* session = static_cast<TCPSession*>(base);

                session->RefThis();
                int retval = write(session->GetSocket(), broadcastBuffer.GetBufferToSend(), broadcastBuffer.Size());
                if (retval < 0)
                {
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                    {
                        // 재시도 대상
                    }
                    else if (errno == EINTR)
                    {
                        // 다시 시도 가능
                    }
                }
                session->ReleaseThisRef();
            }

            // task 정리.
            services.broadPool->Release(broadcastTask);
            broadcastBuffer.Clear();
        }

        broadcastList.clear();
    }
}


bool TCPServer::MakeSessionWorkers() 
{
    managers.AddManager(&sessionManager);

    std::unique_ptr<SessionReader> reader = nullptr;
    std::unique_ptr<SessionWriter> writer = nullptr;
    std::unique_ptr<Broadcaster> broadcaster = nullptr;
    try
    {
        uint32_t shardID = 0;
        for (auto& epoll_unique : epoll_pool)
        {
            EPOLL_DATA_REUSEPORT* epoll_pointer = epoll_unique.get();
            epoll_pointer->ChangeStyle(true);
            reader = std::make_unique<SessionReader>(shardID, epoll_pointer, services, isRecvGateClose);
            if (reader == nullptr || reader->Initialize() == false)
            {
                throw false;
            }
            else
            {
                //std::cout << "Reader " << i << " is Ready" << std::endl;    
                //sleep(1);
            }

            writer = std::make_unique<SessionWriter>(shardID, epoll_pointer, services, &latency); 
            if (writer == nullptr || writer->Initialize() == false) 
            {
                throw false;
            }
            else 
            {
                //std::cout << "Writer " << i << " is Ready" << std::endl;    
                //sleep(1);
            }


            broadcaster = std::make_unique<Broadcaster>(shardID, epoll_pointer, services); 
            if (broadcaster == nullptr || broadcaster->Initialize() == false) 
            {
                throw false;
            }
            else 
            {
                //std::cout << "Writer " << i << " is Ready" << std::endl;    
                //sleep(1);
            }

            //aoiWorker = std::make_unique<AOIEventWorker>(gameElement, shardID);
            //std::cout << "Push " << i << " Start" << std::endl;  
            recverPool.AddElement(std::move(reader));
            senderPool.AddElement(std::move(writer));
            broadcastPool.AddElement(std::move(broadcaster));
            //std::cout << "Push " << i << " is Ready" << std::endl; 
            shardID++;
        }
    }
    catch(...)
    {
        return false;
    }
    
    return true;
}
