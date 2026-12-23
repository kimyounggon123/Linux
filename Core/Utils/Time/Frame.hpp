#ifndef FRAME_H
#define FRAME_H

#include <thread>
#include <chrono>
#include <iomanip>
#include <ctime>

using namespace std::chrono_literals;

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

class Timepoint
{
public:

    enum class Type : uint8_t
    {
        Normal,
        RECV__PROCESS,
        PROCESS_START__PROCESS_END,
        PROCESS__SEND,
        LAST_DUMMY
    };

private:
    Type type;
    Clock::time_point startPoint;
    Clock::time_point endPoint;
public:
    Timepoint();
    Timepoint(Type type);
    Timepoint(const Timepoint& other);
    Timepoint& operator=(const Timepoint&);
    ~Timepoint() = default;

    void Reset();
    void StartRecording();
    void EndRecording();

    
    std::chrono::duration<double, std::milli> GetDurationMs();
    const unsigned long GetStart() const;
    const unsigned long GetEnd() const;
};

#endif