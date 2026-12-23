#include "Frame.hpp"


Frame::Frame(unsigned long frame):
    frameMs(std::chrono::milliseconds(static_cast<unsigned long>(1000 / frame))),
    now(Clock::now()), previous(Clock::now()), nextTick(Clock::now()),
    dt(Clock::duration::min())
{}
Frame::~Frame()
{}

void Frame::FrameStart()
{
    now = Clock::now();
    dt = now - previous;
}
const Clock::duration Frame::GetDelta()
{
    return dt;
}
void Frame::FrameEnd()
{
    previous = now;
    nextTick +=  frameMs;
}

void Frame::WaitFix()
{
    std::this_thread::sleep_until(nextTick);
}

void Frame::WaitVariable()
{
    if (dt > frameMs) return;
    std::this_thread::sleep_for(frameMs - dt);
}



Timepoint::Timepoint():
    type(Type::Normal), 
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
    startPoint = Clock::now();
    endPoint = Clock::now();
}
void Timepoint::StartRecording() {startPoint = Clock::now();}
void Timepoint::EndRecording() {endPoint = Clock::now();}

std::chrono::duration<double, std::milli> Timepoint::GetDurationMs() 
{ 
    if (endPoint < startPoint) return std::chrono::duration<double, std::milli>(0.0);
    return endPoint - startPoint;
}

const unsigned long Timepoint::GetStart() const {return startPoint.time_since_epoch().count();}
const unsigned long Timepoint::GetEnd() const {return endPoint.time_since_epoch().count();}

