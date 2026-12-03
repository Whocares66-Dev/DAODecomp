#include "CancelAbilityTargetingMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CancelAbilityTargetingMessage::s_classInfo = {-1, 0};
unsigned int CancelAbilityTargetingMessage::GetType::s_guard;

// From src/Messaging/0x00774D60_CancelAbilityTargetingMessage_GetType.cpp
// FUNCTION: 0x00774D60
void *CancelAbilityTargetingMessage::GetType()
{
    if ((CancelAbilityTargetingMessage::GetType::s_guard & 1) == 0)
    {
        CancelAbilityTargetingMessage::GetType::s_guard = CancelAbilityTargetingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774DA0_CancelAbilityTargetingMessage_InitType.cpp
// FUNCTION: 0x00774DA0
void CancelAbilityTargetingMessage::InitType()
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

// From src/Messaging/0x007782D0_CancelAbilityTargetingMessage_Create.cpp
// FUNCTION: 0x007782D0
Messages::Message *CancelAbilityTargetingMessage::Create()
{
    return new CancelAbilityTargetingMessage();
}

// From src/Messaging/0x0077E880_CancelAbilityTargetingMessage_Clone.cpp
// FUNCTION: 0x0077E880
void *CancelAbilityTargetingMessage::Clone()
{
    return new CancelAbilityTargetingMessage(*this);
}

// From src/Messaging/0x0077E8F0_CancelAbilityTargetingMessage_GetName.cpp
// FUNCTION: 0x0077E8F0
void *CancelAbilityTargetingMessage::GetName()
{
    static ECBase::ECString s_name(L"CancelAbilityTargetingMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CancelAbilityTargetingMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CancelAbilityTargetingMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CancelAbilityTargetingMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CancelAbilityTargetingMessage::vf20(int,int,int,int)
{}
