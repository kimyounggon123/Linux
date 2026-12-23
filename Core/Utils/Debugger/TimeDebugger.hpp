#ifndef TIMEDEBUGGER_H
#define TIMEDEBUGGER_H

#include "../Time/Frame.hpp"
#include <vector>

class TimeDebugger
{
    uint32_t capacity;
    std::vector<Timepoint> points;
    Timepoint latest;
    Timepoint fastest;

public:
    TimeDebugger(uint32_t capacity = 1000);
    TimeDebugger(const TimeDebugger&) = delete;
    TimeDebugger& operator=(const TimeDebugger&) = delete;
    ~TimeDebugger() = default;

    void AddTimepoint(Timepoint point);
    Timepoint GetFastest();
    Timepoint GetLatest();



    
    static std::ostringstream GetTimeSTR()
    {
        std::time_t now = std::time(nullptr);
        std::tm localTime{};
        localtime_r(&now, &localTime); // Linux 기준
        std::ostringstream oss;
        oss << std::put_time(&localTime, "%H:%M:%S");
        return oss;

        /*
        using namespace std::chrono;

        auto now = system_clock::now();
        auto time = system_clock::to_time_t(now);

        std::tm localTime{};
        localtime_r(&time, &localTime);

        std::ostringstream oss;

        auto ms = duration_cast<milliseconds>(
            now.time_since_epoch()
        ) % 1000;

        oss << std::put_time(&localTime, "%H:%M:%S")
            << '.'
            << std::setw(3) << std::setfill('0')
            << ms.count();

        return oss;
        */
    }
};


#include <mutex>
#include <condition_variable>
class ThreadSafeTimeDebugger
{   
    std::mutex mtx;
    TimeDebugger debugger;

public:
    ThreadSafeTimeDebugger() = default;
    ThreadSafeTimeDebugger(const ThreadSafeTimeDebugger&) = delete;
    ThreadSafeTimeDebugger& operator=(const ThreadSafeTimeDebugger&) = delete;
    ~ThreadSafeTimeDebugger() = default;

    void AddTimepoint(Timepoint point)
    {
        std::lock_guard<std::mutex> lock(mtx);
        debugger.AddTimepoint(point);
    }
    Timepoint GetFastest()
    {
        std::lock_guard<std::mutex> lock(mtx);
        return debugger.GetFastest();
    }
    Timepoint GetLatest()
    {
        std::lock_guard<std::mutex> lock(mtx);
        return debugger.GetLatest();
    }

};
// extern ThreadSafeTimeDebugger recvDebugger;
// extern ThreadSafeTimeDebugger sendDebugger;
#endif