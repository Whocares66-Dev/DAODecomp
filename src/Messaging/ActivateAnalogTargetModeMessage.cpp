#include "../../include/ActivateAnalogTargetModeMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007723A0_ActivateAnalogTargetModeMessage_GetType.cpp
// FUNCTION: 0x007723A0
void * ActivateAnalogTargetModeMessage::GetType()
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

// From src/Messaging/0x007723E0_ActivateAnalogTargetModeMessage_InitType.cpp
// FUNCTION: 0x007723E0
void * ActivateAnalogTargetModeMessage::InitType()
{
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0) {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777340_ActivateAnalogTargetModeMessage_Create.cpp
// FUNCTION: 0x00777340
Messages::Message * ActivateAnalogTargetModeMessage::Create()
{
    return new ActivateAnalogTargetModeMessage();
}

// From src/Messaging/0x0077AE90_ActivateAnalogTargetModeMessage_Clone.cpp
// FUNCTION: 0x0077AE90
void * ActivateAnalogTargetModeMessage::Clone()
{
    return new ActivateAnalogTargetModeMessage(*this);
}

// From src/Messaging/0x0077AF00_ActivateAnalogTargetModeMessage_GetName.cpp
// FUNCTION: 0x0077AF00
void * ActivateAnalogTargetModeMessage::GetName()
{
    static std::wstring s_name(L"ActivateAnalogTargetModeMessage");
    return &s_name;
}
