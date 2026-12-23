#include "TimeDebugger.hpp"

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
