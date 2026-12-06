#include "PCH/CorePCH.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"

// From src/Messaging/0x004E4230_RimLoadedMessage_GetType.cpp
// FUNCTION: 0x004E4230
void *RimLoadedMessage::GetType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004E4270_RimUnloadedMessage_GetType.cpp
// FUNCTION: 0x004E4270
void *RimUnloadedMessage::GetType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
