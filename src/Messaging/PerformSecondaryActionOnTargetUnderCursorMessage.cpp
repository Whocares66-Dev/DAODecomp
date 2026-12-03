#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard;

// From
// src/Messaging/0x00774E00_PerformSecondaryActionOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774E00
void *PerformSecondaryActionOnTargetUnderCursorMessage::GetType()
{
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00774E40_PerformSecondaryActionOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774E40
void PerformSecondaryActionOnTargetUnderCursorMessage::InitType()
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
// src/Messaging/0x00778470_PerformSecondaryActionOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778470
Messages::Message *PerformSecondaryActionOnTargetUnderCursorMessage::Create()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage();
}

// From
// src/Messaging/0x0077E960_PerformSecondaryActionOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E960
void *PerformSecondaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformSecondaryActionOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0077E9D0_PerformSecondaryActionOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E9D0
void *PerformSecondaryActionOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformSecondaryActionOnTargetUnderCursorMessage::vf20(int,int,int,int)
{}
