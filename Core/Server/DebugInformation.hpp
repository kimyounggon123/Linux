#ifndef DEBUGINFORMATION_H
#define DEBUGINFORMATION_H

#include <atomic>
#include <cstdint>
#include <cmath>

#include <algorithm>
#include "../Utils/Containor/Containors.hpp"
#include "../Utils/Containor/ThreadSafeContainor.hpp"


class LatencyStates
{
    // latency
    uint32_t maxSize;

    std::mutex mtx;
    std::vector<double> latencies;
public:
    struct Result 
    { 
        double avg, P95, P99, Max;
        Result(): avg(0.0), P95(0.0), P99(0.0), Max(0.0) {}
        Result(double avg, double P95, double P99, double Max): avg(avg), P95(P95), P99(P99), Max(Max) {}
    };

    LatencyStates(uint32_t maxSize);
    ~LatencyStates() = default;

    void Add(double latency);
    Result GetLatency();

    void Clear();
    void Resize();
};


class DebugPage
{
    bool isDebugMode;

    // error count 
    std::atomic<uint32_t> ErrorCount;
public:
    DebugPage();
    ~DebugPage() = default;

    void IncreseError();
    const uint32_t GetErrorCount();

    void TurnDebugMode(bool turn);
    bool IsDebugModeOn();
};

extern DebugPage debug;

#endif