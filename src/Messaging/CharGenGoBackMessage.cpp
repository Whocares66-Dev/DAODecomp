#include "CharGenGoBackMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenGoBackMessage::s_classInfo = {-1, 0};
unsigned int CharGenGoBackMessage::GetType::s_guard;

// From src/Messaging/0x00775920_CharGenGoBackMessage_GetType.cpp
// FUNCTION: 0x00775920
void *CharGenGoBackMessage::GetType()
{
    if ((CharGenGoBackMessage::GetType::s_guard & 1) == 0)
    {
        CharGenGoBackMessage::GetType::s_guard = CharGenGoBackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775960_CharGenGoBackMessage_InitType.cpp
// FUNCTION: 0x00775960
void CharGenGoBackMessage::InitType()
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

// From src/Messaging/0x00779200_CharGenGoBackMessage_Create.cpp
// FUNCTION: 0x00779200
void *CharGenGoBackMessage::Create()
{
    return new CharGenGoBackMessage();
}

// From src/Messaging/0x0077F860_CharGenGoBackMessage_Clone.cpp
// FUNCTION: 0x0077F860
void *CharGenGoBackMessage::Clone()
{
    return new CharGenGoBackMessage(*this);
}

// From src/Messaging/0x0077F8D0_CharGenGoBackMessage_GetName.cpp
// FUNCTION: 0x0077F8D0
void *CharGenGoBackMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenGoBackMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenGoBackMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenGoBackMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenGoBackMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenGoBackMessage::vf20(int,int,int,int)
{}
