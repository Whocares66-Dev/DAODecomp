#include "SetForwardingIdMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetForwardingIdMessage::s_classInfo = {-1, 0};
unsigned int SetForwardingIdMessage::GetType::s_guard;

// From
// src/Messaging/0x00619270_SetForwardingIdMessage_SetForwardingIdMessage.cpp
// FUNCTION: 0x00619270
SetForwardingIdMessage::SetForwardingIdMessage() : Messages::Message()
{
}

// From
// src/Messaging/0x006192D0_SetForwardingIdMessage_SetForwardingIdMessage_constSetForwardingIdMessage.cpp
// FUNCTION: 0x006192D0
SetForwardingIdMessage::SetForwardingIdMessage(const SetForwardingIdMessage &other)
    : Messages::Message(other), name(other.name)
{
}

// From src/Messaging/0x00619A80_SetForwardingIdMessage_Create.cpp
// FUNCTION: 0x00619A80
void *SetForwardingIdMessage::Create()
{
    return new SetForwardingIdMessage();
}

// From src/Messaging/0x0061AAF0_SetForwardingIdMessage_GetType.cpp
// FUNCTION: 0x0061AAF0
void *SetForwardingIdMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061AB20_SetForwardingIdMessage_Clone.cpp
// FUNCTION: 0x0061AB20
void *SetForwardingIdMessage::Clone()
{
    return new SetForwardingIdMessage(*this);
}

// From src/Messaging/0x0061AB90_SetForwardingIdMessage_InitType.cpp
// FUNCTION: 0x0061AB90
void SetForwardingIdMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0061ABB0_SetForwardingIdMessage_GetName.cpp
// FUNCTION: 0x0061ABB0
void *SetForwardingIdMessage::GetName()
{
    static ECBase::ECString s_name(L"SetForwardingIdMessage");
    return &s_name;
}
