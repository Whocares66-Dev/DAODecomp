#include "CharGenUploadInfoMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenUploadInfoMessage::s_classInfo = {-1, 0};
unsigned int CharGenUploadInfoMessage::GetType::s_guard;

// From src/Messaging/0x007352B0_CharGenUploadInfoMessage_GetType.cpp
// FUNCTION: 0x007352B0
void *CharGenUploadInfoMessage::GetType()
{
    if ((CharGenUploadInfoMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUploadInfoMessage::GetType::s_guard = CharGenUploadInfoMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007352F0_CharGenUploadInfoMessage_InitType.cpp
// FUNCTION: 0x007352F0
void CharGenUploadInfoMessage::InitType()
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

// From src/Messaging/0x00735350_CharGenUploadInfoMessage_GetName.cpp
// FUNCTION: 0x00735350
void *CharGenUploadInfoMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenUploadInfoMessage");
    return &s_name;
}

// From src/Messaging/0x00735F80_CharGenUploadInfoMessage_Create.cpp
// FUNCTION: 0x00735F80
Messages::Message *CharGenUploadInfoMessage::Create()
{
    return new CharGenUploadInfoMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenUploadInfoMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUploadInfoMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUploadInfoMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenUploadInfoMessage::vf20(int, int, int, int)
{
}
