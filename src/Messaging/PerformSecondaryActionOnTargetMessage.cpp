#include "../../include/PerformSecondaryActionOnTargetMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771680_PerformSecondaryActionOnTargetMessage_GetType.cpp
// FUNCTION: 0x00771680
void* PerformSecondaryActionOnTargetMessage::GetType()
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

// From src/Messaging/0x007716C0_PerformSecondaryActionOnTargetMessage_InitType.cpp
// FUNCTION: 0x007716C0
void* PerformSecondaryActionOnTargetMessage::InitType()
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

// From src/Messaging/0x00776BA0_PerformSecondaryActionOnTargetMessage_Create.cpp
// FUNCTION: 0x00776BA0
void* PerformSecondaryActionOnTargetMessage::Create()
{
    return new PerformSecondaryActionOnTargetMessage();
}

// From src/Messaging/0x00779C30_PerformSecondaryActionOnTargetMessage_Clone.cpp
// FUNCTION: 0x00779C30
void* PerformSecondaryActionOnTargetMessage::Clone()
{
    return new PerformSecondaryActionOnTargetMessage(*this);
}

// From src/Messaging/0x00779CA0_PerformSecondaryActionOnTargetMessage_GetName.cpp
// FUNCTION: 0x00779CA0
void* PerformSecondaryActionOnTargetMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"PerformSecondaryActionOnTargetMessage");
    return &s_name;
}
