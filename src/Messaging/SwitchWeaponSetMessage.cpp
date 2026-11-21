#include "../../include/SwitchWeaponSetMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0069E3E0_SwitchWeaponSetMessage_GetType.cpp
// FUNCTION: 0x0069E3E0
void* SwitchWeaponSetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0069E420_SwitchWeaponSetMessage_InitType.cpp
// FUNCTION: 0x0069E420
void* SwitchWeaponSetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x0069FD40_SwitchWeaponSetMessage_Clone.cpp
// FUNCTION: 0x0069FD40
void* SwitchWeaponSetMessage::Clone()
{
    return new SwitchWeaponSetMessage(*this);
}

// From src/Messaging/0x0069FDB0_SwitchWeaponSetMessage_GetName.cpp
// FUNCTION: 0x0069FDB0
void* SwitchWeaponSetMessage::GetName()
{
    static std::wstring s_name(L"SwitchWeaponSetMessage");
    return &s_name;
}

// From src/Messaging/0x00778AF0_SwitchWeaponSetMessage_Create.cpp
// FUNCTION: 0x00778AF0
void* SwitchWeaponSetMessage::Create()
{
    return new SwitchWeaponSetMessage();
}
