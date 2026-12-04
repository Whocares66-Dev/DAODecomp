#include "CharGenSaveInfoMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSaveInfoMessage::s_classInfo = {-1, 0};
unsigned int CharGenSaveInfoMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x007353C0_CharGenSaveInfoMessage_GetType.cpp
// FUNCTION: 0x007353C0
void *CharGenSaveInfoMessage::GetType()
{
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard = CharGenSaveInfoMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00735400_CharGenSaveInfoMessage_InitType.cpp
// FUNCTION: 0x00735400
void CharGenSaveInfoMessage::InitType()
{
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSaveInfoMessage::GetType::s_guard = CharGenSaveInfoMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00735460_CharGenSaveInfoMessage_GetName.cpp
// FUNCTION: 0x00735460
void *CharGenSaveInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSaveInfoMessage");
    return &s_name;
}

// From src/Messaging/0x00735FE0_CharGenSaveInfoMessage_Create.cpp
// FUNCTION: 0x00735FE0
Messages::Message *CharGenSaveInfoMessage::Create()
{
    return new CharGenSaveInfoMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSaveInfoMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSaveInfoMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSaveInfoMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSaveInfoMessage::vf20(int, int, int, int)
{
}
