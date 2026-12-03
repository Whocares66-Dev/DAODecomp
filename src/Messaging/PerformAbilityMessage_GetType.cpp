// The original translation unit of the object 0x00772620..0x007726C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PerformAbilityMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
void *PerformAbilityMessage::GetType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void PerformAbilityMessage::InitType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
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
