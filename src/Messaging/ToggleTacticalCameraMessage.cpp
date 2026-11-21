#include "../../include/ToggleTacticalCameraMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771900_ToggleTacticalCameraMessage_GetType.cpp
// FUNCTION: 0x00771900
void* ToggleTacticalCameraMessage::GetType()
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

// From src/Messaging/0x00771940_ToggleTacticalCameraMessage_InitType.cpp
// FUNCTION: 0x00771940
void * ToggleTacticalCameraMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x00776D20_ToggleTacticalCameraMessage_Create.cpp
// FUNCTION: 0x00776D20
void * ToggleTacticalCameraMessage::Create()
{
    return new ToggleTacticalCameraMessage();
}

// From src/Messaging/0x00779FB0_ToggleTacticalCameraMessage_Clone.cpp
// FUNCTION: 0x00779FB0
void * ToggleTacticalCameraMessage::Clone()
{
    return new ToggleTacticalCameraMessage(*this);
}

// From src/Messaging/0x0077A020_ToggleTacticalCameraMessage_GetName.cpp
// FUNCTION: 0x0077A020
void * ToggleTacticalCameraMessage::GetName()
{
    static std::wstring s_name(L"ToggleTacticalCameraMessage");
    return (void*)&s_name;
}
