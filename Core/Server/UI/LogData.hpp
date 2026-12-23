#ifndef LOGDATA_H
#define LOGDATA_H

#include "../../Utils/Debugger/TimeDebugger.hpp"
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


struct LogData
{    
    uint8_t senderCode;
    uint32_t userID;
    std::string content;
    
    LogData():senderCode(0), userID(0) 
    {
        content.reserve(80);
    }
    LogData(uint8_t senderCode, uint32_t userID):senderCode(senderCode), userID(userID) {}
};

#endif