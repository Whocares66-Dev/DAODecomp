#include "MarkAllCodexAsReadMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo MarkAllCodexAsReadMessage::s_classInfo = {-1, 0};
unsigned int MarkAllCodexAsReadMessage::GetType::s_guard;

// From src/Messaging/0x007746C0_MarkAllCodexAsReadMessage_GetType.cpp
// FUNCTION: 0x007746C0
void *MarkAllCodexAsReadMessage::GetType()
{
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkAllCodexAsReadMessage::GetType::s_guard = MarkAllCodexAsReadMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774700_MarkAllCodexAsReadMessage_InitType.cpp
// FUNCTION: 0x00774700
void MarkAllCodexAsReadMessage::InitType()
{
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkAllCodexAsReadMessage::GetType::s_guard = MarkAllCodexAsReadMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00776AE0_MarkAllCodexAsReadMessage_Create.cpp
// FUNCTION: 0x00776AE0
void *MarkAllCodexAsReadMessage::Create()
{
    return new MarkAllCodexAsReadMessage();
}

// From src/Messaging/0x0077DEE0_MarkAllCodexAsReadMessage_Clone.cpp
// FUNCTION: 0x0077DEE0
void *MarkAllCodexAsReadMessage::Clone()
{
    return new MarkAllCodexAsReadMessage(*this);
}

// From src/Messaging/0x0077DF50_MarkAllCodexAsReadMessage_GetName.cpp
// FUNCTION: 0x0077DF50
void *MarkAllCodexAsReadMessage::GetName()
{
    static ECBase::ECString s_name(L"MarkAllCodexAsReadMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void MarkAllCodexAsReadMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkAllCodexAsReadMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void MarkAllCodexAsReadMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void MarkAllCodexAsReadMessage::vf20(int,int,int,int)
{}
