#include "CharGenSelectBackgroundMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo CharGenSelectBackgroundMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectBackgroundMessage::GetType::s_guard;

// From
// src/Messaging/0x00734C90_CharGenSelectBackgroundMessage_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00734C90
inline CharGenSelectBackgroundMessage::CharGenSelectBackgroundMessage()
{
    creatureId = 0;
    previousBackgroundId = 0;
    backgroundId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734CB0_CharGenSelectBackgroundMessage_GetType.cpp
// FUNCTION: 0x00734CB0
void *CharGenSelectBackgroundMessage::GetType()
{
    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectBackgroundMessage::GetType::s_guard = CharGenSelectBackgroundMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734CF0_CharGenSelectBackgroundMessage_InitType.cpp
// FUNCTION: 0x00734CF0
void CharGenSelectBackgroundMessage::InitType()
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

// From src/Messaging/0x00734DA0_CharGenSelectBackgroundMessage_GetName.cpp
// FUNCTION: 0x00734DA0
void *CharGenSelectBackgroundMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectBackgroundMessage");
    return &s_name;
}

// From src/Messaging/0x00735D90_CharGenSelectBackgroundMessage_Create.cpp
// FUNCTION: 0x00735D90
void *CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage *p = new CharGenSelectBackgroundMessage();
    return p;
}

// FUNCTION: 0x00734D50
void CharGenSelectBackgroundMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousBackgroundId);
    input->ReadUInt32(&backgroundId);
    input->ReadUInt32(&rebuildPaperdoll);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectBackgroundMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenSelectBackgroundMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectBackgroundMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectBackgroundMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectBackgroundMessage::vf20(int, int, int, int)
{
}
