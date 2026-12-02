#include "PerformAbilityMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PerformAbilityMessage::s_classInfo = {-1, 0};
unsigned int PerformAbilityMessage::GetType::s_guard;

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
void *PerformAbilityMessage::GetType()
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

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void PerformAbilityMessage::InitType()
{
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00775FF0_PerformAbilityMessage_Create.cpp
// FUNCTION: 0x00775FF0
void *PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
}

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
void *PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
void *PerformAbilityMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformAbilityMessage");
    return &s_name;
}

// FUNCTION: 0x007FC120
void PerformAbilityMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&abilityId);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
}
