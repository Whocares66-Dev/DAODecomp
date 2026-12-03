#include "SelectPreviousHostileTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectPreviousHostileTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousHostileTargetMessage::GetType::s_guard;

// From src/Messaging/0x007728A0_SelectPreviousHostileTargetMessage_GetType.cpp
// FUNCTION: 0x007728A0
void *SelectPreviousHostileTargetMessage::GetType()
{
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007728E0_SelectPreviousHostileTargetMessage_InitType.cpp
// FUNCTION: 0x007728E0
void SelectPreviousHostileTargetMessage::InitType()
{
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777400_SelectPreviousHostileTargetMessage_Create.cpp
// FUNCTION: 0x00777400
Messages::GameMessage *SelectPreviousHostileTargetMessage::Create()
{
    return new SelectPreviousHostileTargetMessage();
}

// From src/Messaging/0x0077B5A0_SelectPreviousHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B5A0
void *SelectPreviousHostileTargetMessage::Clone()
{
    return new SelectPreviousHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B610_SelectPreviousHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B610
void *SelectPreviousHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousHostileTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousHostileTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousHostileTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousHostileTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousHostileTargetMessage::vf20(int,int,int,int)
{}
