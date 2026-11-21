#include "../../include/HideUberAlertMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0062EF30_HideUberAlertMessage_GetType.cpp
// FUNCTION: 0x0062EF30
void* HideUberAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EF60_HideUberAlertMessage_InitType.cpp
// FUNCTION: 0x0062EF60
void* HideUberAlertMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x0062F060_HideUberAlertMessage_Create.cpp
// FUNCTION: 0x0062F060
void* HideUberAlertMessage::Create()
{
    return new HideUberAlertMessage();
}

// From src/Messaging/0x0062F480_HideUberAlertMessage_Clone.cpp
// FUNCTION: 0x0062F480
void* HideUberAlertMessage::Clone()
{
    return new HideUberAlertMessage(*this);
}

// From src/Messaging/0x0062F4F0_HideUberAlertMessage_GetName.cpp
// FUNCTION: 0x0062F4F0
void* HideUberAlertMessage::GetName()
{
    static std::wstring s_name(L"HideUberAlertMessage");
    return (void*)&s_name;
}
