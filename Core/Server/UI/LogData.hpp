#ifndef LOGDATA_H
#define LOGDATA_H

#include "../../Utils/Debugger/Timepoint.hpp"
#include "../../Utils/Debugger/Log.hpp"
#include "../../Utils/Debugger/GUI.hpp"
#include "../../Utils/Input/TerminalInput.hpp"

#include "../../Utils/Containor/ThreadSafeContainor.hpp"
#include "../Session/BasicSession.hpp"

enum class SenderCode : uint8_t
{
    Server = 1,
    Command,
    System,
    LAST_DUMMY
};

enum class MessageCode : uint32_t
{
    Start = 1,
    TryShutdown,
    ShutdownComplete,

    CloseGate,
    OpenGate,

    TryDisconnectAllClient,
    FinishDisconnectAllClient,
    TryWashPipe,
    FinishWashPipe,

    CommandError,
    LAST_DUMMY
};

struct LogData
{    
    uint8_t senderCode;
    uint32_t msgCode;
    uint32_t userID;
    
    LogData():senderCode(0), msgCode(0), userID(0) {}
    LogData(uint8_t senderCode, uint32_t msgCode, uint32_t userID):senderCode(senderCode), msgCode(msgCode), userID(userID) {}
};

#endif