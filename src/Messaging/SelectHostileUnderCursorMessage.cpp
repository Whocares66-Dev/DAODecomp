#include "SelectHostileUnderCursorMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectHostileUnderCursorMessage::s_classInfo = {-1, 0};
unsigned int SelectHostileUnderCursorMessage::GetType::s_guard;

// From src/Messaging/0x00774050_SelectHostileUnderCursorMessage_GetType.cpp
// FUNCTION: 0x00774050
void *SelectHostileUnderCursorMessage::GetType()
{
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774090_SelectHostileUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774090
void SelectHostileUnderCursorMessage::InitType()
{
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00776550_SelectHostileUnderCursorMessage_Create.cpp
// FUNCTION: 0x00776550
void *SelectHostileUnderCursorMessage::Create()
{
    return new SelectHostileUnderCursorMessage();
}

// From src/Messaging/0x0077D700_SelectHostileUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077D700
void *SelectHostileUnderCursorMessage::Clone()
{
    return new SelectHostileUnderCursorMessage(*this);
}

// From src/Messaging/0x0077D770_SelectHostileUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077D770
void *SelectHostileUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectHostileUnderCursorMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectHostileUnderCursorMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHostileUnderCursorMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectHostileUnderCursorMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectHostileUnderCursorMessage::vf20(int,int,int,int)
{}
