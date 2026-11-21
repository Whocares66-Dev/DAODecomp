#include "../../include/HideAbilityHeaderMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0069ED70_HideAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x0069ED70
void* HideAbilityHeaderMessage::GetType()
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

// From src/Messaging/0x007759C0_HideAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x007759C0
void * HideAbilityHeaderMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((DAT_00C1D264 & 1) == 0)) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00779910_HideAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779910
void * HideAbilityHeaderMessage::Create()
{
    return new HideAbilityHeaderMessage();
}

// From src/Messaging/0x0077F940_HideAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077F940
void * HideAbilityHeaderMessage::Clone()
{
    return new HideAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077F9B0_HideAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077F9B0
void * HideAbilityHeaderMessage::GetName()
{
    static std::wstring s_name(L"HideAbilityHeaderMessage");
    return &s_name;
}
