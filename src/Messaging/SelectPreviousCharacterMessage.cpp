#include "SelectPreviousCharacterMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectPreviousCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectPreviousCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773DB0_SelectPreviousCharacterMessage_GetType.cpp
// FUNCTION: 0x00773DB0
void *SelectPreviousCharacterMessage::GetType()
{
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773DF0_SelectPreviousCharacterMessage_InitType.cpp
// FUNCTION: 0x00773DF0
void SelectPreviousCharacterMessage::InitType()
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

// From src/Messaging/0x00776330_SelectPreviousCharacterMessage_Create.cpp
// FUNCTION: 0x00776330
void *SelectPreviousCharacterMessage::Create()
{
    return new SelectPreviousCharacterMessage();
}

// From src/Messaging/0x0077D380_SelectPreviousCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D380
void *SelectPreviousCharacterMessage::Clone()
{
    Messages::Message *p = new SelectPreviousCharacterMessage(*this);
    return p;
}

// From src/Messaging/0x0077D3F0_SelectPreviousCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D3F0
void *SelectPreviousCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPreviousCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectPreviousCharacterMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCharacterMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectPreviousCharacterMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectPreviousCharacterMessage::vf20(int,int,int,int)
{}
