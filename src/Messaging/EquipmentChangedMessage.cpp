#include "PCH/GUIPCH.h"
#include "EquipmentChangedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo EquipmentChangedMessage::s_classInfo = {-1, 0};
unsigned int EquipmentChangedMessage::GetType::s_guard;

// From src/Messaging/0x007B1E10_EquipmentChangedMessage_GetType.cpp
// FUNCTION: 0x007B1E10
void *EquipmentChangedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007B1E40_EquipmentChangedMessage_Clone.cpp
// FUNCTION: 0x007B1E40
void *EquipmentChangedMessage::Clone()
{
    return new EquipmentChangedMessage(*this);
}

// From src/Messaging/0x007B1EB0_EquipmentChangedMessage_InitType.cpp
// FUNCTION: 0x007B1EB0
void EquipmentChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007B1ED0_EquipmentChangedMessage_GetName.cpp
// FUNCTION: 0x007B1ED0
void *EquipmentChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"EquipmentChangedMessage");
    return &s_name;
}
