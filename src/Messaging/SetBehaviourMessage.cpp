#include "SetBehaviourMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetBehaviourMessage::s_classInfo = {-1, 0};
unsigned int SetBehaviourMessage::GetType::s_guard;

// From src/Messaging/0x007AC200_SetBehaviourMessage_GetType.cpp
// FUNCTION: 0x007AC200
void *SetBehaviourMessage::GetType()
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

// From src/Messaging/0x007AC240_SetBehaviourMessage_InitType.cpp
// FUNCTION: 0x007AC240
void SetBehaviourMessage::InitType()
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

// From src/Messaging/0x007AC5E0_SetBehaviourMessage_Create.cpp
// FUNCTION: 0x007AC5E0
void *SetBehaviourMessage::Create()
{
    return new SetBehaviourMessage();
}

// From src/Messaging/0x007ACA00_SetBehaviourMessage_Clone.cpp
// FUNCTION: 0x007ACA00
void *SetBehaviourMessage::Clone()
{
    return new SetBehaviourMessage(*this);
}

// From src/Messaging/0x007ACA70_SetBehaviourMessage_GetName.cpp
// FUNCTION: 0x007ACA70
void *SetBehaviourMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBehaviourMessage");
    return &s_name;
}
