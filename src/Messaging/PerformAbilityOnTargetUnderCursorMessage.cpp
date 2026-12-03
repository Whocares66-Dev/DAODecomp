#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard;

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
