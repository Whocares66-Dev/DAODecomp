#include "../../include/DoLogoutMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x006195B0_DoLogoutMessage_Create.cpp
// FUNCTION: 0x006195B0
void * DoLogoutMessage::Create()
{
    return new DoLogoutMessage;
}

// From src/Messaging/0x00619C80_DoLogoutMessage_GetType.cpp
// FUNCTION: 0x00619C80
void * DoLogoutMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619CB0_DoLogoutMessage_Clone.cpp
// FUNCTION: 0x00619CB0
void * DoLogoutMessage::Clone()
{
    DoLogoutMessage* p = new DoLogoutMessage(*this);
    return p;
}

// From src/Messaging/0x00619D20_DoLogoutMessage_InitType.cpp
// FUNCTION: 0x00619D20
void * DoLogoutMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void *)1;
}

// From src/Messaging/0x00619D40_DoLogoutMessage_GetName.cpp
// FUNCTION: 0x00619D40
void * DoLogoutMessage::GetName()
{
    static std::wstring s_name(L"DoLogoutMessage");
    return &s_name;
}
