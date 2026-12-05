#include "PCH/GUIPCH.h"
#include "CharGenSelectRaceMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include <new>

Messages::ClassInfo CharGenSelectRaceMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectRaceMessage::GetType::s_guard;

// From
// src/Messaging/0x00734920_CharGenSelectRaceMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00734920
inline CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    creatureId = 0;
    previousRaceId = 0;
    raceId = 0;
    rebuildPaperdoll = 0;
}

#pragma inline_depth(0)
void dao_emit_CharGenSelectRaceMessage_ctor(void *p)
{
    ::new (p) CharGenSelectRaceMessage();
}
#pragma inline_depth()

// From src/Messaging/0x00734940_CharGenSelectRaceMessage_GetType.cpp
// FUNCTION: 0x00734940
void *CharGenSelectRaceMessage::GetType()
{
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0)
    {
        CharGenSelectRaceMessage::GetType::s_guard = CharGenSelectRaceMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00734980_CharGenSelectRaceMessage_InitType.cpp
// FUNCTION: 0x00734980
void CharGenSelectRaceMessage::InitType()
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

// From src/Messaging/0x007349E0_CharGenSelectRaceMessage_GetName.cpp
// FUNCTION: 0x007349E0
void *CharGenSelectRaceMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenSelectRaceMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenSelectRaceMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectRaceMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenSelectRaceMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenSelectRaceMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00734D50
void CharGenSelectRaceMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&previousRaceId);
    input->ReadUInt32(&raceId);
    input->ReadUInt32(&rebuildPaperdoll);
}
