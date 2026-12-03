#include "SelectNextHostileTargetMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNextHostileTargetMessage::s_classInfo = {-1, 0};
unsigned int SelectNextHostileTargetMessage::GetType::s_guard;

// From src/Messaging/0x00772800_SelectNextHostileTargetMessage_GetType.cpp
// FUNCTION: 0x00772800
void *SelectNextHostileTargetMessage::GetType()
{
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772840_SelectNextHostileTargetMessage_InitType.cpp
// FUNCTION: 0x00772840
void SelectNextHostileTargetMessage::InitType()
{
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007773A0_SelectNextHostileTargetMessage_Create.cpp
// FUNCTION: 0x007773A0
Messages::Message *SelectNextHostileTargetMessage::Create()
{
    return new SelectNextHostileTargetMessage();
}

// From src/Messaging/0x0077B4C0_SelectNextHostileTargetMessage_Clone.cpp
// FUNCTION: 0x0077B4C0
void *SelectNextHostileTargetMessage::Clone()
{
    return new SelectNextHostileTargetMessage(*this);
}

// From src/Messaging/0x0077B530_SelectNextHostileTargetMessage_GetName.cpp
// FUNCTION: 0x0077B530
void *SelectNextHostileTargetMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextHostileTargetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextHostileTargetMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextHostileTargetMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextHostileTargetMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextHostileTargetMessage::vf20(int,int,int,int)
{}
