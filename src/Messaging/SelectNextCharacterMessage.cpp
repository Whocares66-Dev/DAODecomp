#include "SelectNextCharacterMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectNextCharacterMessage::s_classInfo = {-1, 0};
unsigned int SelectNextCharacterMessage::GetType::s_guard;

// From src/Messaging/0x00773D10_SelectNextCharacterMessage_GetType.cpp
// FUNCTION: 0x00773D10
void *SelectNextCharacterMessage::GetType()
{
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773D50_SelectNextCharacterMessage_InitType.cpp
// FUNCTION: 0x00773D50
void SelectNextCharacterMessage::InitType()
{
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007762D0_SelectNextCharacterMessage_Create.cpp
// FUNCTION: 0x007762D0
void *SelectNextCharacterMessage::Create()
{
    return new SelectNextCharacterMessage();
}

// From src/Messaging/0x0077D2A0_SelectNextCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D2A0
void *SelectNextCharacterMessage::Clone()
{
    return new SelectNextCharacterMessage(*this);
}

// From src/Messaging/0x0077D310_SelectNextCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D310
void *SelectNextCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectNextCharacterMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCharacterMessage::Read(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SelectNextCharacterMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCharacterMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SelectNextCharacterMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SelectNextCharacterMessage::vf20(int,int,int,int)
{}
