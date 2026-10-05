#ifndef GAMEPACKETTYPEEX_H
#define GAMEPACKETTYPEEX_H


#include "../../Core/Server/Packet/Packet.hpp"

enum class GamePacketType
{
    Move = ChangeToUINT(PacketType::LAST_DUMMY),

    LAST_DUMMY
};
#endif