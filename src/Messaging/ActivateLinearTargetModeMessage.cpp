#include "ActivateLinearTargetModeMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ActivateLinearTargetModeMessage::s_classInfo = {-1, 0};
unsigned int ActivateLinearTargetModeMessage::GetType::s_guard;

// From src/Messaging/0x00772300_ActivateLinearTargetModeMessage_GetType.cpp
// FUNCTION: 0x00772300
void *ActivateLinearTargetModeMessage::GetType()
{
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772340_ActivateLinearTargetModeMessage_InitType.cpp
// FUNCTION: 0x00772340
void ActivateLinearTargetModeMessage::InitType()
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

// From src/Messaging/0x007772E0_ActivateLinearTargetModeMessage_Create.cpp
// FUNCTION: 0x007772E0
Messages::Message *ActivateLinearTargetModeMessage::Create()
{
    return new ActivateLinearTargetModeMessage();
}

// From src/Messaging/0x0077ADB0_ActivateLinearTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077ADB0
void *ActivateLinearTargetModeMessage::Clone()
{
    return new ActivateLinearTargetModeMessage(*this);
}

// From src/Messaging/0x0077AE20_ActivateLinearTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AE20
void *ActivateLinearTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateLinearTargetModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ActivateLinearTargetModeMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateLinearTargetModeMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateLinearTargetModeMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ActivateLinearTargetModeMessage::vf20(int,int,int,int)
{}
