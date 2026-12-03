// The original translation unit of the object 0x007FBF70..0x007FC080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenStartMessage.h"
#include "ECBase/ECString.h"

// From src/Messaging/0x007FBF70_CharGenStartMessage_GetType.cpp
// FUNCTION: 0x007FBF70
void *CharGenStartMessage::GetType()
{
    if ((CharGenStartMessage::GetType::s_guard & 1) == 0)
    {
        CharGenStartMessage::GetType::s_guard = CharGenStartMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBFB0_CharGenStartMessage_InitType.cpp
// FUNCTION: 0x007FBFB0
void CharGenStartMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x007FC010_CharGenStartMessage_GetName.cpp
// FUNCTION: 0x007FC010
void *CharGenStartMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenStartMessage");
    return &s_name;
}
