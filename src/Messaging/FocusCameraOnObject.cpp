#include "../../include/FocusCameraOnObject.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0062EAB0_FocusCameraOnObject_GetType.cpp
// FUNCTION: 0x0062EAB0
void* FocusCameraOnObject::GetType()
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

// From src/Messaging/0x0062EAF0_FocusCameraOnObject_InitType.cpp
// FUNCTION: 0x0062EAF0
void* FocusCameraOnObject::InitType()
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

// From src/Messaging/0x0062F110_FocusCameraOnObject_Clone.cpp
// FUNCTION: 0x0062F110
void* FocusCameraOnObject::Clone()
{
    return new FocusCameraOnObject(*this);
}

// From src/Messaging/0x0062F180_FocusCameraOnObject_GetName.cpp
// FUNCTION: 0x0062F180
void* FocusCameraOnObject::GetName()
{
    static std::wstring s_name(L"FocusCameraOnObject");
    return &s_name;
}

// From src/Messaging/0x00776D80_FocusCameraOnObject_Create.cpp
// FUNCTION: 0x00776D80
void* FocusCameraOnObject::Create()
{
    return new FocusCameraOnObject();
}
