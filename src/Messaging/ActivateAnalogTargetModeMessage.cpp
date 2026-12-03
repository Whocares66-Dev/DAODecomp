#include "ActivateAnalogTargetModeMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ActivateAnalogTargetModeMessage::s_classInfo = {-1, 0};
unsigned int ActivateAnalogTargetModeMessage::GetType::s_guard;

// From src/Messaging/0x007723A0_ActivateAnalogTargetModeMessage_GetType.cpp
// FUNCTION: 0x007723A0
void *ActivateAnalogTargetModeMessage::GetType()
{
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007723E0_ActivateAnalogTargetModeMessage_InitType.cpp
// FUNCTION: 0x007723E0
void ActivateAnalogTargetModeMessage::InitType()
{
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777340_ActivateAnalogTargetModeMessage_Create.cpp
// FUNCTION: 0x00777340
Messages::Message *ActivateAnalogTargetModeMessage::Create()
{
    return new ActivateAnalogTargetModeMessage();
}

// From src/Messaging/0x0077AE90_ActivateAnalogTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077AE90
void *ActivateAnalogTargetModeMessage::Clone()
{
    return new ActivateAnalogTargetModeMessage(*this);
}

// From src/Messaging/0x0077AF00_ActivateAnalogTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AF00
void *ActivateAnalogTargetModeMessage::GetName()
{
    static ECBase::ECString s_name(L"ActivateAnalogTargetModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ActivateAnalogTargetModeMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateAnalogTargetModeMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ActivateAnalogTargetModeMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ActivateAnalogTargetModeMessage::vf20(int,int,int,int)
{}
