#include "../../include/PerformAbilityMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C360C4;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772620_PerformAbilityMessage_GetType.cpp
// FUNCTION: 0x00772620
void* PerformAbilityMessage::GetType()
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

// From src/Messaging/0x00772660_PerformAbilityMessage_InitType.cpp
// FUNCTION: 0x00772660
void* PerformAbilityMessage::InitType()
{
    if ((DAT_00C360C4 & 1) == 0) {
        DAT_00C360C4 = DAT_00C360C4 | 1;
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

// From src/Messaging/0x00775FF0_PerformAbilityMessage_Create.cpp
// FUNCTION: 0x00775FF0
void* PerformAbilityMessage::Create()
{
    return new PerformAbilityMessage();
}

// From src/Messaging/0x0077B210_PerformAbilityMessage_Clone.cpp
// FUNCTION: 0x0077B210
void* PerformAbilityMessage::Clone()
{
    return new PerformAbilityMessage(*this);
}

// From src/Messaging/0x0077B290_PerformAbilityMessage_GetName.cpp
// FUNCTION: 0x0077B290
void* PerformAbilityMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityMessage");
    return &s_name;
}
