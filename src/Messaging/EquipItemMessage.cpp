#include "EquipItemMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo EquipItemMessage::s_classInfo = {-1, 0};
unsigned int EquipItemMessage::GetType::s_guard;

// From src/Messaging/0x00773820_EquipItemMessage_GetType.cpp
// FUNCTION: 0x00773820
void *EquipItemMessage::GetType()
{
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard = EquipItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773860_EquipItemMessage_InitType.cpp
// FUNCTION: 0x00773860
void EquipItemMessage::InitType()
{
    if ((EquipItemMessage::GetType::s_guard & 1) == 0)
    {
        EquipItemMessage::GetType::s_guard = EquipItemMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007789F0_EquipItemMessage_Create.cpp
// FUNCTION: 0x007789F0
void *EquipItemMessage::Create()
{
    return new EquipItemMessage();
}

// From src/Messaging/0x0077CB90_EquipItemMessage_Clone.cpp
// FUNCTION: 0x0077CB90
void *EquipItemMessage::Clone()
{
    return new EquipItemMessage(*this);
}

// From src/Messaging/0x0077CC00_EquipItemMessage_GetName.cpp
// FUNCTION: 0x0077CC00
void *EquipItemMessage::GetName()
{
    static ECBase::ECString s_name(L"EquipItemMessage");
    return &s_name;
}
