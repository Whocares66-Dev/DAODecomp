#include "../../include/BuyItemMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007EAF60_BuyItemMessage_Create.cpp
// FUNCTION: 0x007EAF60
void* BuyItemMessage::Create()
{
    return new BuyItemMessage();
}

// From src/Messaging/0x007EB0C0_BuyItemMessage_GetType.cpp
// FUNCTION: 0x007EB0C0
void* BuyItemMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007EB0F0_BuyItemMessage_Clone.cpp
// FUNCTION: 0x007EB0F0
void* BuyItemMessage::Clone()
{
    return new BuyItemMessage(*this);
}

// From src/Messaging/0x007EB170_BuyItemMessage_InitType.cpp
// FUNCTION: 0x007EB170
void* BuyItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x007EB190_BuyItemMessage_GetName.cpp
// FUNCTION: 0x007EB190
void* BuyItemMessage::GetName()
{
    static std::wstring s_name(L"BuyItemMessage");
    return &s_name;
}


