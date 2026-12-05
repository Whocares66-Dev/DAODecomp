#include "PCH/GUIPCH.h"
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnTargetUnderCursorMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnTargetUnderCursorMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnTargetUnderCursorMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnTargetUnderCursorMessage::vf20(int, int, int, int)
{
}
