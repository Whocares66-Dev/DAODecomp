#include "../../include/ReConnectMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl atexit(void (__cdecl *func)(void));

// From src/Messaging/0x004744B0_ReConnectMessage_GetType.cpp
// FUNCTION: 0x004744B0
void * ReConnectMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004744E0_ReConnectMessage_InitType.cpp
// FUNCTION: 0x004744E0
void * ReConnectMessage::InitType()
{
    if ((ReConnectMessage::GetType::s_guard & 1) == 0) {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00475040_ReConnectMessage_Create.cpp
// FUNCTION: 0x00475040
void * __cdecl ReConnectMessage::Create()
{
    return new ReConnectMessage();
}

// From src/Messaging/0x00475980_ReConnectMessage_Clone.cpp
// FUNCTION: 0x00475980
void * ReConnectMessage::Clone()
{
    return new ReConnectMessage(*this);
}

// From src/Messaging/0x004759F0_ReConnectMessage_GetName.cpp
// FUNCTION: 0x004759F0
void * ReConnectMessage::GetName()
{
    static std::wstring s_name(L"ReConnectMessage");
    return &s_name;
}

