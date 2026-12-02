#include "CharGenSelectRaceMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CharGenSelectRaceMessage::s_classInfo = {-1, 0};
unsigned int CharGenSelectRaceMessage::GetType::s_guard;

// From
// src/Messaging/0x00734920_CharGenSelectRaceMessage_CharGenSelectRaceMessage.cpp
// FUNCTION: 0x00734920
inline CharGenSelectRaceMessage::CharGenSelectRaceMessage()
{
    creatureId = 0;
    unk8 = 0;
    raceId = 0;
    rebuildPaperdoll = 0;
}

// From src/Messaging/0x00734940_CharGenSelectRaceMessage_GetType.cpp
// FUNCTION: 0x00734940
void *CharGenSelectRaceMessage::GetType()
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

// From src/Messaging/0x00735C10_CharGenSelectRaceMessage_Create.cpp
// FUNCTION: 0x00735C10
void *CharGenSelectRaceMessage::Create()
{
    return new CharGenSelectRaceMessage();
}

// From src/Messaging/0x00736230_CharGenSelectRaceMessage_Clone.cpp
// FUNCTION: 0x00736230
void *CharGenSelectRaceMessage::Clone()
{
    return new CharGenSelectRaceMessage(*this);
}
