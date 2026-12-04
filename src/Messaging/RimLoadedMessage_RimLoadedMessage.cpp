// The original translation unit of the object 0x007749E0..0x00774B10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>

__forceinline RimLoadedMessage::NameStorage::NameStorage()
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString();
}

__forceinline RimLoadedMessage::NameStorage::NameStorage(const NameStorage &other)
{
    reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(
        *reinterpret_cast<const ECBase::ECString *>(other.storage));
}

// From src/Messaging/0x007749E0_RimLoadedMessage_RimLoadedMessage.cpp
// FUNCTION: 0x007749E0
RimLoadedMessage::RimLoadedMessage()
{
}

// From src/Messaging/0x00774A40_RimLoadedMessage_InitType.cpp
// FUNCTION: 0x00774A40
void RimLoadedMessage::InitType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x00774AA0_RimLoadedMessage_RimLoadedMessage_constRimLoadedMessage.cpp
// FUNCTION: 0x00774AA0
RimLoadedMessage::RimLoadedMessage(const RimLoadedMessage &other) : Messages::GameMessage(other), rimName(other.rimName)
{
}
