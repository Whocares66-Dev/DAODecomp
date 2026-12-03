// The original translation unit of the object 0x007346E0..0x007347F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenResetCreatureMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x007346E0_CharGenResetCreatureMessage_GetType.cpp
// FUNCTION: 0x007346E0
void *CharGenResetCreatureMessage::GetType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734720_CharGenResetCreatureMessage_InitType.cpp
// FUNCTION: 0x00734720
void CharGenResetCreatureMessage::InitType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0)
    {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00734780_CharGenResetCreatureMessage_GetName.cpp
// FUNCTION: 0x00734780
void *CharGenResetCreatureMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenResetCreatureMessage");
    return &s_name;
}
