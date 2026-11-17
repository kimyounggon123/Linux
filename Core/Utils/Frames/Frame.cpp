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