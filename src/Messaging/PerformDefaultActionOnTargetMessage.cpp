#include "PerformDefaultActionOnTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformDefaultActionOnTargetMessage::s_classInfo = {-1, 0};
unsigned int PerformDefaultActionOnTargetMessage::GetType::s_guard;

// From src/Messaging/0x007715E0_PerformDefaultActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x007715E0
void *PerformDefaultActionOnTargetMessage::GetType()
{
    if ((PerformDefaultActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformDefaultActionOnTargetMessage::GetType::s_guard = PerformDefaultActionOnTargetMessage::GetType::s_guard | 1;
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
// src/Messaging/0x00771620_PerformDefaultActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x00771620
void PerformDefaultActionOnTargetMessage::InitType()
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

// From src/Messaging/0x00776B40_PerformDefaultActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776B40
void *PerformDefaultActionOnTargetMessage::Create()
{
    return new PerformDefaultActionOnTargetMessage();
}

// From src/Messaging/0x00779B50_PerformDefaultActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779B50
void *PerformDefaultActionOnTargetMessage::Clone()
{
    return new PerformDefaultActionOnTargetMessage(*this);
}

// From src/Messaging/0x00779BC0_PerformDefaultActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779BC0
void *PerformDefaultActionOnTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformDefaultActionOnTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void PerformDefaultActionOnTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformDefaultActionOnTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void PerformDefaultActionOnTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void PerformDefaultActionOnTargetMessage::vf20(int,int,int,int)
{}
