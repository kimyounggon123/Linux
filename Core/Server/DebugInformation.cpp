#include "DebugInformation.hpp"


LatencyStates::LatencyStates(uint32_t maxSize): maxSize(maxSize)
{
    latencies.reserve(maxSize);
}

void LatencyStates::Add(double latency)
{
    std::lock_guard<std::mutex> lock(mtx);
    if (latencies.size() == maxSize) return;
    latencies.push_back(latency);
}


LatencyStates::Result LatencyStates::GetLatency()
{
    std::lock_guard<std::mutex> lock(mtx);
    if (latencies.empty()) return LatencyStates::Result{0.0, 0.0, 0.0, 0.0};
    
    double total = 0.0;
    for (double emt : latencies) total += emt;
    double avg = total / static_cast<double>(latencies.size());

    std::sort(latencies.begin(), latencies.end());

    size_t n = latencies.size();
    size_t p95Index = static_cast<size_t>(std::ceil(n * 0.95)) - 1;
    size_t p99Index = static_cast<size_t>(std::ceil(n * 0.99)) - 1;
    
    // 값이 크게 나오는 경우
    if (p95Index >= n) p95Index = n - 1;
    if (p99Index >= n) p99Index = n - 1;

    double p95 = latencies[p95Index];
    double p99 = latencies[p99Index];
    double maxVal = latencies.back();

    return LatencyStates::Result{avg, p95, p99, maxVal};
}

void LatencyStates::Clear()
{
    std::lock_guard<std::mutex> lock(mtx);
    if (latencies.size() == maxSize) latencies.clear();
}
void LatencyStates::Resize()
{
    std::lock_guard<std::mutex> lock(mtx);
    if (latencies.size() == maxSize) latencies.erase(latencies.begin(), latencies.begin() + (latencies.size() / 2));
}


DebugPage debug;
DebugPage::DebugPage(): isDebugMode(false), ErrorCount(0) {}
void DebugPage::IncreseError() {ErrorCount.fetch_add(1);}
const uint32_t DebugPage::GetErrorCount() {return ErrorCount.load();}
void DebugPage::TurnDebugMode(bool turn) {isDebugMode = turn;}
bool DebugPage::IsDebugModeOn() {return isDebugMode;}