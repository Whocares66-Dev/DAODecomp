#include "CharGenSelectSpecializationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectSpecializationMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectSpecializationMessage::GetType::s_guard;

// From src/Messaging/0x00734B80_CharGenSelectSpecializationMessage_GetType.cpp
// FUNCTION: 0x00734B80
void *CharGenSelectSpecializationMessage::GetType()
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

// From src/Messaging/0x00734BC0_CharGenSelectSpecializationMessage_InitType.cpp
// FUNCTION: 0x00734BC0
void CharGenSelectSpecializationMessage::InitType()
{
    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectSpecializationMessage::GetType::s_guard = CharGenSelectSpecializationMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00734C20_CharGenSelectSpecializationMessage_GetName.cpp
// FUNCTION: 0x00734C20
void *CharGenSelectSpecializationMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectSpecializationMessage");
    return &s_name;
}

// From src/Messaging/0x00735D10_CharGenSelectSpecializationMessage_Create.cpp
// FUNCTION: 0x00735D10
void *CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}

// From src/Messaging/0x00736330_CharGenSelectSpecializationMessage_Clone.cpp
// FUNCTION: 0x00736330
void *CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}
