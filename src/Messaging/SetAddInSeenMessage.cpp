#include "SetAddInSeenMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetAddInSeenMessage::s_classInfo = {-1, 0};
unsigned int SetAddInSeenMessage::GetType::s_guard;

// From src/Messaging/0x004B27F0_SetAddInSeenMessage_GetType.cpp
// FUNCTION: 0x004B27F0
void *SetAddInSeenMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B2820_SetAddInSeenMessage_InitType.cpp
// FUNCTION: 0x004B2820
void SetAddInSeenMessage::InitType()
{
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B3220_SetAddInSeenMessage_Create.cpp
// FUNCTION: 0x004B3220
void *SetAddInSeenMessage::Create()
{
    return new SetAddInSeenMessage();
}

// From src/Messaging/0x004B3A30_SetAddInSeenMessage_Clone.cpp
// FUNCTION: 0x004B3A30
void *SetAddInSeenMessage::Clone()
{
    return new SetAddInSeenMessage(*this);
}

// From src/Messaging/0x004B3AA0_SetAddInSeenMessage_GetName.cpp
// FUNCTION: 0x004B3AA0
void *SetAddInSeenMessage::GetName()
{
    static ECBase::ECString s_name(L"SetAddInSeenMessage");
    return &s_name;
}
