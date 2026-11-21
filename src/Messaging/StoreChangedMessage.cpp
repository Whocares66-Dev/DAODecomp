#include "../../include/StoreChangedMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00729160_StoreChangedMessage_GetType.cpp
// FUNCTION: 0x00729160
void* StoreChangedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00729190_StoreChangedMessage_Clone.cpp
// FUNCTION: 0x00729190
void* StoreChangedMessage::Clone()
{
    return new StoreChangedMessage(*this);
}

// From src/Messaging/0x00729200_StoreChangedMessage_InitType.cpp
// FUNCTION: 0x00729200
void* StoreChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x00729220_StoreChangedMessage_GetName.cpp
// FUNCTION: 0x00729220
void* StoreChangedMessage::GetName()
{
    static std::wstring s_name(L"StoreChangedMessage");
    return &s_name;
}
