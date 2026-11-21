#include "../../include/OpenStoreMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0064DCF0_OpenStoreMessage_GetType.cpp
// FUNCTION: 0x0064DCF0
void* OpenStoreMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DD20_OpenStoreMessage_InitType.cpp
// FUNCTION: 0x0064DD20
void* OpenStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00652780_OpenStoreMessage_Clone.cpp
// FUNCTION: 0x00652780
void* OpenStoreMessage::Clone()
{
    return new OpenStoreMessage(*this);
}

// From src/Messaging/0x006527F0_OpenStoreMessage_GetName.cpp
// FUNCTION: 0x006527F0
void* OpenStoreMessage::GetName()
{
    static std::wstring s_name(L"OpenStoreMessage");
    return &s_name;
}
