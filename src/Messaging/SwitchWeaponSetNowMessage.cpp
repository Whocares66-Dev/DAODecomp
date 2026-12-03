#include "SwitchWeaponSetNowMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SwitchWeaponSetNowMessage::s_classInfo = {-1, 0};
unsigned int SwitchWeaponSetNowMessage::GetType::s_guard;

// From src/Messaging/0x00773950_SwitchWeaponSetNowMessage_GetType.cpp
// FUNCTION: 0x00773950
void *SwitchWeaponSetNowMessage::GetType()
{
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetNowMessage::GetType::s_guard = SwitchWeaponSetNowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773990_SwitchWeaponSetNowMessage_InitType.cpp
// FUNCTION: 0x00773990
void SwitchWeaponSetNowMessage::InitType()
{
    if ((SwitchWeaponSetNowMessage::GetType::s_guard & 1) == 0)
    {
        SwitchWeaponSetNowMessage::GetType::s_guard = SwitchWeaponSetNowMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778B70_SwitchWeaponSetNowMessage_Create.cpp
// FUNCTION: 0x00778B70
void *__cdecl SwitchWeaponSetNowMessage::Create()
{
    return new SwitchWeaponSetNowMessage();
}

// From src/Messaging/0x0077CD50_SwitchWeaponSetNowMessage_Clone.cpp
// FUNCTION: 0x0077CD50
void *SwitchWeaponSetNowMessage::Clone()
{
    return new SwitchWeaponSetNowMessage(*this);
}

// From src/Messaging/0x0077CDC0_SwitchWeaponSetNowMessage_GetName.cpp
// FUNCTION: 0x0077CDC0
void *SwitchWeaponSetNowMessage::GetName()
{
    static ECBase::ECString s_name(L"SwitchWeaponSetNowMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SwitchWeaponSetNowMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SwitchWeaponSetNowMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SwitchWeaponSetNowMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SwitchWeaponSetNowMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SwitchWeaponSetNowMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SwitchWeaponSetNowMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&field4);
}
