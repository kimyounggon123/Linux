#ifndef FRAME_H
#define FRAME_H

#include <thread>
#include <chrono>

using Clock = std::chrono::steady_clock;
class Frame
{
    std::chrono::milliseconds frameMs;
    Clock::time_point now;
    Clock::time_point previous;
    Clock::time_point nextTick; // 이 tick에 도달할 때 까지 sleep

    Clock::duration dt;
public:
    Frame(unsigned long frame);
    ~Frame();

    void FrameStart();
    const Clock::duration GetDelta();
    void FrameEnd();
    void WaitFix();
    void WaitVariable();
};

#endif