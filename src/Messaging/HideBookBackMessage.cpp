#include "../../include/HideBookBackMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00716B70_HideBookBackMessage_Create.cpp
// FUNCTION: 0x00716B70
Messages::Message* HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}

// From src/Messaging/0x00716F60_HideBookBackMessage_GetType.cpp
// FUNCTION: 0x00716F60
void * HideBookBackMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716F90_HideBookBackMessage_Clone.cpp
// FUNCTION: 0x00716F90
void * HideBookBackMessage::Clone()
{
    return new HideBookBackMessage(*this);
}

// From src/Messaging/0x00717000_HideBookBackMessage_InitType.cpp
// FUNCTION: 0x00717000
void * HideBookBackMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00717020_HideBookBackMessage_GetName.cpp
// FUNCTION: 0x00717020
void * HideBookBackMessage::GetName()
{
    static std::wstring s_name(L"HideBookBackMessage");
    return &s_name;
}
