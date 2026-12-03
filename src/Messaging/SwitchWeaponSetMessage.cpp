#include "SwitchWeaponSetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SwitchWeaponSetMessage::s_classInfo = {-1, 0};
unsigned int SwitchWeaponSetMessage::GetType::s_guard;

// From src/Messaging/0x0069E3E0_SwitchWeaponSetMessage_GetType.cpp
// FUNCTION: 0x0069E3E0
void *SwitchWeaponSetMessage::GetType()
{
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetMessage::GetType::s_guard = SwitchWeaponSetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E420_SwitchWeaponSetMessage_InitType.cpp
// FUNCTION: 0x0069E420
void SwitchWeaponSetMessage::InitType()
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

// From src/Messaging/0x0069FD40_SwitchWeaponSetMessage_Clone.cpp
// FUNCTION: 0x0069FD40
void *SwitchWeaponSetMessage::Clone()
{
    return new SwitchWeaponSetMessage(*this);
}

// From src/Messaging/0x0069FDB0_SwitchWeaponSetMessage_GetName.cpp
// FUNCTION: 0x0069FDB0
void *SwitchWeaponSetMessage::GetName()
{
    static ECBase::ECString s_name(L"SwitchWeaponSetMessage");
    return &s_name;
}

// From src/Messaging/0x00778AF0_SwitchWeaponSetMessage_Create.cpp
// FUNCTION: 0x00778AF0
void *SwitchWeaponSetMessage::Create()
{
    return new SwitchWeaponSetMessage();
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SwitchWeaponSetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&unk4);
}
