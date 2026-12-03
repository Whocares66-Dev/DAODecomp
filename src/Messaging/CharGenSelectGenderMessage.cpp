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
    previousGenderId = 0;
    genderId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734810_CharGenSelectGenderMessage_GetType.cpp
// FUNCTION: 0x00734810
void *CharGenSelectGenderMessage::GetType()
{
    if ((CharGenSelectGenderMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectGenderMessage::GetType::s_guard = CharGenSelectGenderMessage::GetType::s_guard | 1;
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectGenderMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectGenderMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectGenderMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectGenderMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x00734D50
void CharGenSelectGenderMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousGenderId);
    input->ReadUInt32(&genderId);
    input->ReadUInt32(&rebuildPaperdoll);
}
