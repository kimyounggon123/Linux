#ifndef DEBUGINFORMATION_H
#define DEBUGINFORMATION_H

#include <atomic>
#include <cstdint>

class DebugPage
{
    bool isDebugMode;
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