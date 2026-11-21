#include "../../include/CraftItemMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00725B90_CraftItemMessage_Create.cpp
// FUNCTION: 0x00725B90
void* CraftItemMessage::Create()
{
    return new CraftItemMessage();
}

// From src/Messaging/0x00725D40_CraftItemMessage_GetType.cpp
// FUNCTION: 0x00725D40
void* CraftItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725D70_CraftItemMessage_Clone.cpp
// FUNCTION: 0x00725D70
void* CraftItemMessage::Clone()
{
    return new CraftItemMessage(*this);
}

// From src/Messaging/0x00725DE0_CraftItemMessage_InitType.cpp
// FUNCTION: 0x00725DE0
void* CraftItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00725E00_CraftItemMessage_GetName.cpp
// FUNCTION: 0x00725E00
void* CraftItemMessage::GetName()
{
    static std::wstring s_name(L"CraftItemMessage");
    return &s_name;
}
