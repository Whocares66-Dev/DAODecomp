#include "PerformSecondaryActionOnTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformSecondaryActionOnTargetMessage::s_classInfo = {-1, 0};
unsigned int PerformSecondaryActionOnTargetMessage::GetType::s_guard;

// From
// src/Messaging/0x00771680_PerformSecondaryActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x00771680
void *PerformSecondaryActionOnTargetMessage::GetType()
{
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard = PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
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
// src/Messaging/0x007716C0_PerformSecondaryActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x007716C0
void PerformSecondaryActionOnTargetMessage::InitType()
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
// src/Messaging/0x00776BA0_PerformSecondaryActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776BA0
void *PerformSecondaryActionOnTargetMessage::Create()
{
    return new PerformSecondaryActionOnTargetMessage();
}

// From src/Messaging/0x00779C30_PerformSecondaryActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779C30
void *PerformSecondaryActionOnTargetMessage::Clone()
{
    return new PerformSecondaryActionOnTargetMessage(*this);
}

// From
// src/Messaging/0x00779CA0_PerformSecondaryActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779CA0
void *PerformSecondaryActionOnTargetMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformSecondaryActionOnTargetMessage::vf20(int,int,int,int)
{}
