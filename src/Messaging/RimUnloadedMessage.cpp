#include "RimUnloadedMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RimUnloadedMessage::s_classInfo = {-1, 0};
unsigned int RimUnloadedMessage::GetType::s_guard;

// From src/Messaging/0x00774B10_RimUnloadedMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x00774B10
RimUnloadedMessage::RimUnloadedMessage()
{
}

// From src/Messaging/0x00774B70_RimUnloadedMessage_InitType.cpp
// FUNCTION: 0x00774B70
void RimUnloadedMessage::InitType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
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

// From
// src/Messaging/0x00774BD0_RimUnloadedMessage_RimUnloadedMessage_constRimUnloadedMessage.cpp
// FUNCTION: 0x00774BD0
RimUnloadedMessage::RimUnloadedMessage(const RimUnloadedMessage &other) : Messages::GameMessage(other), name(other.name)
{
}

// From src/Messaging/0x0077E500_RimUnloadedMessage_Clone.cpp
// FUNCTION: 0x0077E500
void *RimUnloadedMessage::Clone()
{
    return new RimUnloadedMessage(*this);
}

// From src/Messaging/0x0077E570_RimUnloadedMessage_GetName.cpp
// FUNCTION: 0x0077E570
void *RimUnloadedMessage::GetName()
{
    static ECBase::ECString s_name(L"RimUnloadedMessage");
    return &s_name;
}

// From
// src/Messaging/0x00A58390_RimUnloadedMessage_RimUnloadedMessage_FromName.cpp
// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}
