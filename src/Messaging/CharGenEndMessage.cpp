// The original translation unit of CharGenEndMessage (0x007FC080..0x007FC160).

#include "PCH/GUIPCH.h"
#include "CharGenEndMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include "PerformAbilityMessage.h"

Messages::ClassInfo CharGenEndMessage::s_classInfo = {-1, 0};

unsigned int CharGenEndMessage::GetType::s_guard;

// From src/Messaging/0x007FC080_CharGenEndMessage_GetType.cpp
// FUNCTION: 0x007FC080
void *CharGenEndMessage::GetType()
{
    if ((CharGenEndMessage::GetType::s_guard & 1) == 0)
    {
        CharGenEndMessage::GetType::s_guard = CharGenEndMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC0C0_CharGenEndMessage_InitType.cpp
// FUNCTION: 0x007FC0C0
void CharGenEndMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x007FC120
void PerformAbilityMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&abilityId);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
}

// the exe folds this body with 0x007FC120
void CharGenEndMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&isLevelUp);
    input->ReadUInt32(&confirmed);
}

// From src/Messaging/0x007FC160_CharGenEndMessage_GetName.cpp
// FUNCTION: 0x007FC160
void *CharGenEndMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenEndMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenEndMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CharGenEndMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenEndMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenEndMessage::vf20(int, int, int, int)
{
}
