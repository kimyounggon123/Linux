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

void Timepoint::StartRecording() {startPoint = std::chrono::high_resolution_clock::now();}
void Timepoint::EndRecording() {endPoint = std::chrono::high_resolution_clock::now();}
std::chrono::duration<double, std::milli> Timepoint::GetDuration() { return endPoint - startPoint; }



//////////////////////////// TimeDebugger ////////////////////////////
TimeDebugger::TimeDebugger(uint32_t capacity): capacity(capacity)
{}
void TimeDebugger::AddTimepoint(Timepoint point)
{
    if (points.size() > capacity) return;
    if (point.GetDuration().count() > latest.GetDuration().count()) latest = point;
    if (point.GetDuration().count() < fastest.GetDuration().count()) fastest = point;
    points.push_back(point);
}
Timepoint TimeDebugger::GetFastest() { return fastest; }
Timepoint TimeDebugger::GetLatest() { return latest; }

ThreadSafeTimeDebugger recvDebugger;
ThreadSafeTimeDebugger sendDebugger;
