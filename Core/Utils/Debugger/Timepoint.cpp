#include "Timepoint.hpp"

Timepoint::Timepoint():
    type(Type::LAST_DUMMY), 
    startPoint{}, endPoint{}
{}
Timepoint::Timepoint(Type type): 
    type(type), 
    startPoint{}, endPoint{}
{}
Timepoint::Timepoint(const Timepoint& other):
    type(other.type),
    startPoint(other.startPoint),
    endPoint(other.endPoint)
{}
Timepoint& Timepoint::operator=(const Timepoint& other)
{
    type = other.type;
    startPoint = other.startPoint; endPoint = other.endPoint;
    return *this;
}
void Timepoint::Reset()
{
    startPoint = std::chrono::high_resolution_clock::now();
    endPoint = std::chrono::high_resolution_clock::now();
}
void Timepoint::StartRecording() {startPoint = std::chrono::high_resolution_clock::now();}
void Timepoint::EndRecording() {endPoint = std::chrono::high_resolution_clock::now();}
std::chrono::duration<double, std::milli> Timepoint::GetDurationMs() 
{ 
    auto duration = endPoint - startPoint;
    if (duration.count() < 0.0) return std::chrono::duration<double, std::milli>(0.0);
    return duration;
}



//////////////////////////// TimeDebugger ////////////////////////////
TimeDebugger::TimeDebugger(uint32_t capacity): capacity(capacity)
{}
void TimeDebugger::AddTimepoint(Timepoint point)
{
    if (points.size() > capacity) return;
    if (point.GetDurationMs().count() > latest.GetDurationMs().count()) latest = point;
    if (point.GetDurationMs().count() < fastest.GetDurationMs().count()) fastest = point;
    points.push_back(point);
}
Timepoint TimeDebugger::GetFastest() { return fastest; }
Timepoint TimeDebugger::GetLatest() { return latest; }

ThreadSafeTimeDebugger recvDebugger;
ThreadSafeTimeDebugger sendDebugger;
