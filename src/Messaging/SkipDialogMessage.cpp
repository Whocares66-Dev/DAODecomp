#include "SkipDialogMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SkipDialogMessage::s_classInfo = {-1, 0};
unsigned int SkipDialogMessage::GetType::s_guard;

// From src/Messaging/0x00772440_SkipDialogMessage_GetType.cpp
// FUNCTION: 0x00772440
void *SkipDialogMessage::GetType()
{
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0)
    {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772480_SkipDialogMessage_InitType.cpp
// FUNCTION: 0x00772480
void SkipDialogMessage::InitType()
{
    if ((SkipDialogMessage::GetType::s_guard & 1) == 0)
    {
        SkipDialogMessage::GetType::s_guard = SkipDialogMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// From src/Messaging/0x00776170_SkipDialogMessage_Create.cpp
// FUNCTION: 0x00776170
Messages::Message *SkipDialogMessage::Create()
{
    return new SkipDialogMessage();
}

// From src/Messaging/0x0077AF70_SkipDialogMessage_Clone.cpp
// FUNCTION: 0x0077AF70
void *SkipDialogMessage::Clone()
{
    return new SkipDialogMessage(*this);
}

// From src/Messaging/0x0077AFE0_SkipDialogMessage_GetName.cpp
// FUNCTION: 0x0077AFE0
void *SkipDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"SkipDialogMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SkipDialogMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipDialogMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SkipDialogMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SkipDialogMessage::vf20(int,int,int,int)
{}
