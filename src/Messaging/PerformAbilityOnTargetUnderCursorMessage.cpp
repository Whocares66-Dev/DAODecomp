#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard;

// From
// src/Messaging/0x0070AC70_PerformAbilityOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x0070AC70
void *PerformAbilityOnTargetUnderCursorMessage::GetType()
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

// From
// src/Messaging/0x00774D00_PerformAbilityOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774D00
void PerformAbilityOnTargetUnderCursorMessage::InitType()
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

// From
// src/Messaging/0x00778270_PerformAbilityOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778270
void *PerformAbilityOnTargetUnderCursorMessage::Create()
{
    return new PerformAbilityOnTargetUnderCursorMessage();
}

// From
// src/Messaging/0x0077E7A0_PerformAbilityOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E7A0
void *PerformAbilityOnTargetUnderCursorMessage::Clone()
{
    return new PerformAbilityOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E810_PerformAbilityOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E810
void *PerformAbilityOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnTargetUnderCursorMessage");
    return &s_name;
}
