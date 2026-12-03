#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard;

// From
// src/Messaging/0x0070ACB0_PerformPrimaryActionOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x0070ACB0
void *PerformPrimaryActionOnTargetUnderCursorMessage::GetType()
{
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard = PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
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
// src/Messaging/0x0070ACF0_PerformPrimaryActionOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x0070ACF0
void PerformPrimaryActionOnTargetUnderCursorMessage::InitType()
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
// src/Messaging/0x0070C180_PerformPrimaryActionOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0070C180
void *PerformPrimaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformPrimaryActionOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0070C1F0_PerformPrimaryActionOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0070C1F0
void *PerformPrimaryActionOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    return &s_name;
}

// From
// src/Messaging/0x00778410_PerformPrimaryActionOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778410
Messages::Message *PerformPrimaryActionOnTargetUnderCursorMessage::Create()
{
    return new PerformPrimaryActionOnTargetUnderCursorMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformPrimaryActionOnTargetUnderCursorMessage::vf20(int,int,int,int)
{}
