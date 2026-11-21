#include "../../include/PerformAbilityOnSelectedTargetMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C36110;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774EA0_PerformAbilityOnSelectedTargetMessage_GetType.cpp
// FUNCTION: 0x00774EA0
void* PerformAbilityOnSelectedTargetMessage::GetType()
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

// From src/Messaging/0x00774EE0_PerformAbilityOnSelectedTargetMessage_InitType.cpp
// FUNCTION: 0x00774EE0
void* PerformAbilityOnSelectedTargetMessage::InitType()
{
    if ((DAT_00C36110 & 1) == 0) {
        DAT_00C36110 = DAT_00C36110 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00778330_PerformAbilityOnSelectedTargetMessage_Create.cpp
// FUNCTION: 0x00778330
Messages::Message * PerformAbilityOnSelectedTargetMessage::Create()
{
    return new PerformAbilityOnSelectedTargetMessage();
}

// From src/Messaging/0x0077EA40_PerformAbilityOnSelectedTargetMessage_Clone.cpp
// FUNCTION: 0x0077EA40
void * PerformAbilityOnSelectedTargetMessage::Clone()
{
    return new PerformAbilityOnSelectedTargetMessage(*this);
}

// From src/Messaging/0x0077EAB0_PerformAbilityOnSelectedTargetMessage_GetName.cpp
// FUNCTION: 0x0077EAB0
void * PerformAbilityOnSelectedTargetMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityOnSelectedTargetMessage");
    return &s_name;
}
