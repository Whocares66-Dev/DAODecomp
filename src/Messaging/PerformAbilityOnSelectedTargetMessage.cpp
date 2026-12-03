#include "PerformAbilityOnSelectedTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityOnSelectedTargetMessage::s_classInfo = {-1, 0};
int PerformAbilityOnSelectedTargetMessage::GetType::s_guard;

// From
// src/Messaging/0x00774EA0_PerformAbilityOnSelectedTargetMessage_GetType.cpp
// FUNCTION: 0x00774EA0
void *PerformAbilityOnSelectedTargetMessage::GetType()
{
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard = PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00774EE0_PerformAbilityOnSelectedTargetMessage_InitType.cpp
// FUNCTION: 0x00774EE0
void PerformAbilityOnSelectedTargetMessage::InitType()
{
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard =
            PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00778330_PerformAbilityOnSelectedTargetMessage_Create.cpp
// FUNCTION: 0x00778330
Messages::Message *PerformAbilityOnSelectedTargetMessage::Create()
{
    return new PerformAbilityOnSelectedTargetMessage();
}

// From src/Messaging/0x0077EA40_PerformAbilityOnSelectedTargetMessage_Clone.cpp
// FUNCTION: 0x0077EA40
void *PerformAbilityOnSelectedTargetMessage::Clone()
{
    return new PerformAbilityOnSelectedTargetMessage(*this);
}

// From
// src/Messaging/0x0077EAB0_PerformAbilityOnSelectedTargetMessage_GetName.cpp
// FUNCTION: 0x0077EAB0
void *PerformAbilityOnSelectedTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityOnSelectedTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformAbilityOnSelectedTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnSelectedTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformAbilityOnSelectedTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformAbilityOnSelectedTargetMessage::vf20(int,int,int,int)
{}
