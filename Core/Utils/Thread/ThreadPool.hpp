#ifndef THREADPOOL_H
#define THREADPOOL_H


#include <vector>
#include <thread>
#include <memory>
#include <chrono>
#include <iostream>


namespace ThreadUtil
{
    inline constexpr uint32_t MilliSec = 100;
    inline constexpr uint32_t Sec = 1000;
    //inline constexpr std::chrono::milliseconds UnitInterval = std::chrono::milliseconds(10);

    inline void SleepMs(uint32_t milliseconds) { std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds)); }
    inline void SleepMsUntil(std::chrono::steady_clock::time_point timepoint) { std::this_thread::sleep_until(timepoint); }
    
    inline void Yield() {  std::this_thread::yield(); }
    inline std::thread::id GetThreadID() { return std::this_thread::get_id(); }
    //inline const Clock::time_point GetNow() {return Clock::now();}
};

class Thread
{
protected:
    bool isRunning;
    uint32_t shardID;
    uint64_t lastHeartbeat;

    virtual void Work() {};
private:
    std::thread workerThread;
    void WorkThread();

public:
    Thread(uint32_t shardID): shardID(shardID), isRunning(false), lastHeartbeat(0)
    {}
    virtual ~Thread() 
    {}

    virtual bool Initialize() {return true;}
    void Start(const std::string& where = "None");
    void Stop(const std::string& where = "None");
    bool IsDead() {return isRunning == false;}
    uint32_t GetShardID() const {return shardID;}
};



class ThreadPool
{
    std::vector<std::unique_ptr<Thread>> pool;

public:
    ThreadPool() {}
    ~ThreadPool() 
    {
        pool.clear();
    }


    bool AddElement(std::unique_ptr<Thread> worker);
    void Start(const std::string& where = "None");
    void Stop(const std::string& where = "None");
    const size_t Size() const {return pool.size();} 
};

#endif