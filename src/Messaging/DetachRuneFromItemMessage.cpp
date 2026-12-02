#include "DetachRuneFromItemMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo DetachRuneFromItemMessage::s_classInfo = {-1, 0};
unsigned int DetachRuneFromItemMessage::GetType::s_guard;

// From src/Messaging/0x00606300_DetachRuneFromItemMessage_GetType.cpp
// FUNCTION: 0x00606300
void *DetachRuneFromItemMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606340_DetachRuneFromItemMessage_InitType.cpp
// FUNCTION: 0x00606340
void DetachRuneFromItemMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00607CB0_DetachRuneFromItemMessage_Create.cpp
// FUNCTION: 0x00607CB0
void *DetachRuneFromItemMessage::Create()
{
    DetachRuneFromItemMessage *p = new DetachRuneFromItemMessage();
    return p;
}

// From src/Messaging/0x0060ABC0_DetachRuneFromItemMessage_Clone.cpp
// FUNCTION: 0x0060ABC0
void *DetachRuneFromItemMessage::Clone()
{
    return new DetachRuneFromItemMessage(*this);
}

// From src/Messaging/0x0060AC30_DetachRuneFromItemMessage_GetName.cpp
// FUNCTION: 0x0060AC30
void *DetachRuneFromItemMessage::GetName()
{
    static ECBase::ECString s_name(L"DetachRuneFromItemMessage");
    return &s_name;
}
