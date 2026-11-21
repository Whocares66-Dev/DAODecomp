#include "../../include/SetItemListFilterMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00730850_SetItemListFilterMessage_Create.cpp
// FUNCTION: 0x00730850
void* SetItemListFilterMessage::Create()
{
    return new SetItemListFilterMessage();
}

// From src/Messaging/0x00730C30_SetItemListFilterMessage_GetType.cpp
// FUNCTION: 0x00730C30
void* SetItemListFilterMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730C60_SetItemListFilterMessage_Clone.cpp
// FUNCTION: 0x00730C60
void* SetItemListFilterMessage::Clone()
{
    return new SetItemListFilterMessage(*this);
}

// From src/Messaging/0x00730CD0_SetItemListFilterMessage_InitType.cpp
// FUNCTION: 0x00730CD0
void* SetItemListFilterMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0) {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00730CF0_SetItemListFilterMessage_GetName.cpp
// FUNCTION: 0x00730CF0
void* SetItemListFilterMessage::GetName()
{
    static std::wstring s_name(L"SetItemListFilterMessage");
    return &s_name;
}

