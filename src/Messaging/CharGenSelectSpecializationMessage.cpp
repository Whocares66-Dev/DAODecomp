#include "CharGenSelectSpecializationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectSpecializationMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectSpecializationMessage::GetType::s_guard;

// From src/Messaging/0x00734B80_CharGenSelectSpecializationMessage_GetType.cpp
// FUNCTION: 0x00734B80
void *CharGenSelectSpecializationMessage::GetType()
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectSpecializationMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenSelectSpecializationMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectSpecializationMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectSpecializationMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectSpecializationMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x007FC120
void CharGenSelectSpecializationMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&specializationId);
    input->ReadUInt32(&rebuildPaperdoll);
}
