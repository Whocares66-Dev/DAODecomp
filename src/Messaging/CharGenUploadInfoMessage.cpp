#include "CharGenUploadInfoMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenUploadInfoMessage::s_classInfo = {-1, 0};
unsigned int CharGenUploadInfoMessage::GetType::s_guard;

// From src/Messaging/0x007352B0_CharGenUploadInfoMessage_GetType.cpp
// FUNCTION: 0x007352B0
void *CharGenUploadInfoMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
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

// From src/Messaging/0x007365A0_CharGenUploadInfoMessage_Clone.cpp
// FUNCTION: 0x007365A0
void *CharGenUploadInfoMessage::Clone()
{
    return new CharGenUploadInfoMessage(*this);
}
