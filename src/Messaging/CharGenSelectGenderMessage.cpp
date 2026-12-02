#include "CharGenSelectGenderMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectGenderMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectGenderMessage::GetType::s_guard;

// From
// src/Messaging/0x007347F0_CharGenSelectGenderMessage_CharGenSelectGenderMessage.cpp
// FUNCTION: 0x007347F0
inline CharGenSelectGenderMessage::CharGenSelectGenderMessage()
{
    creatureId = 0;
    unk8 = 0;
    genderId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734810_CharGenSelectGenderMessage_GetType.cpp
// FUNCTION: 0x00734810
void *CharGenSelectGenderMessage::GetType()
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

// From src/Messaging/0x00734850_CharGenSelectGenderMessage_InitType.cpp
// FUNCTION: 0x00734850
void CharGenSelectGenderMessage::InitType()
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

// From src/Messaging/0x007348B0_CharGenSelectGenderMessage_GetName.cpp
// FUNCTION: 0x007348B0
void *CharGenSelectGenderMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectGenderMessage");
    return &s_name;
}

// From src/Messaging/0x00735B90_CharGenSelectGenderMessage_Create.cpp
// FUNCTION: 0x00735B90
void *CharGenSelectGenderMessage::Create()
{
    return new CharGenSelectGenderMessage();
}

// From src/Messaging/0x007361B0_CharGenSelectGenderMessage_Clone.cpp
// FUNCTION: 0x007361B0
void *CharGenSelectGenderMessage::Clone()
{
    return new CharGenSelectGenderMessage(*this);
}
