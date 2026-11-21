#include "../../include/PerformAbilityOnTargetUnderCursorMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0070AC70_PerformAbilityOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x0070AC70
void* PerformAbilityOnTargetUnderCursorMessage::GetType()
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

// From src/Messaging/0x00774D00_PerformAbilityOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774D00
void * PerformAbilityOnTargetUnderCursorMessage::InitType()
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

// From src/Messaging/0x00778270_PerformAbilityOnTargetUnderCursorMessage_Create.cpp
// FUNCTION: 0x00778270
void * PerformAbilityOnTargetUnderCursorMessage::Create()
{
    return new PerformAbilityOnTargetUnderCursorMessage();
}

// From src/Messaging/0x0077E7A0_PerformAbilityOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0077E7A0
void * PerformAbilityOnTargetUnderCursorMessage::Clone()
{
    return new PerformAbilityOnTargetUnderCursorMessage(*this);
}

// From src/Messaging/0x0077E810_PerformAbilityOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0077E810
void * PerformAbilityOnTargetUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityOnTargetUnderCursorMessage");
    return &s_name;
}
