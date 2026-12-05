#include "PCH/GUIPCH.h"
#include "CharGenSelectClassMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include <new>

Messages::ClassInfo CharGenSelectClassMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectClassMessage::GetType::s_guard;

// From
// src/Messaging/0x00734A50_CharGenSelectClassMessage_CharGenSelectClassMessage.cpp
// FUNCTION: 0x00734A50
inline CharGenSelectClassMessage::CharGenSelectClassMessage()
    : creatureId(0), previousClassId(0), classId(0), rebuildPaperdoll(0)
{
}

#pragma inline_depth(0)
void dao_emit_CharGenSelectClassMessage_ctor(void *p)
{
    ::new (p) CharGenSelectClassMessage();
}
#pragma inline_depth()

// From src/Messaging/0x00734A70_CharGenSelectClassMessage_GetType.cpp
// FUNCTION: 0x00734A70
void *CharGenSelectClassMessage::GetType()
{
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard = CharGenSelectClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734AB0_CharGenSelectClassMessage_InitType.cpp
// FUNCTION: 0x00734AB0
void CharGenSelectClassMessage::InitType()
{
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectClassMessage::GetType::s_guard = CharGenSelectClassMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00734B10_CharGenSelectClassMessage_GetName.cpp
// FUNCTION: 0x00734B10
void *CharGenSelectClassMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectClassMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectClassMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectClassMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectClassMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectClassMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00734D50
void CharGenSelectClassMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousClassId);
    input->ReadUInt32(&classId);
    input->ReadUInt32(&rebuildPaperdoll);
}
