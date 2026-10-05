#ifndef AOITASK_H
#define AOITASK_H


// #include "Object/Player.hpp"
// #include "Object/Room.hpp"
#include "Object/ObjectManager.hpp"

#include "../../../Core/Server/Packet/Packet.hpp"
#include "../../../Core/Utils/Containor/ThreadSafeContainor.hpp"



union TaskData
{
    Vector2Float pos; 
};

struct AOITask
{
    enum class Type
    {
        NewPlayer,
        CreateRoom,
        EnterRoom,
        Move,
        
        LAST_DUMMY
    };

    enum class Result
    {
        Try,
        Success,

        CALL_NULL_METHOD,
        Fail,

        LAST_DUMMY
    };

    union Data
    {
        Vector2Float pos; 
    };

    uint32_t sessionID; 
    uint32_t playerID;

    Type type;
    Result result;

    Data data;


    AOITask():
        sessionID(0), playerID(0), type(Type::LAST_DUMMY), result(Result::Try)
    {} 
    AOITask(uint32_t sessionID, uint32_t playerID, Type type, const Data& data):
        sessionID(sessionID), playerID(playerID), type(type), result(Result::Try), data(data)
    {} 

};

using AOITaskPool = CachePool<AOITask>;
using AOITaskPipePool = PipePool<AOITask*>;

static_assert(std::is_default_constructible_v<AOITask>);
static_assert(std::is_destructible_v<AOITask>);
static_assert(std::is_trivially_destructible_v<AOITask>);
#endif