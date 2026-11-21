#include "../../include/DoCreateAccountMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00619840_DoCreateAccountMessage_Create.cpp
// FUNCTION: 0x00619840
Messages::Message* DoCreateAccountMessage::Create()
{
    return new DoCreateAccountMessage();
}

// From src/Messaging/0x0061A010_DoCreateAccountMessage_GetType.cpp
// FUNCTION: 0x0061A010
void* DoCreateAccountMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A040_DoCreateAccountMessage_Clone.cpp
// FUNCTION: 0x0061A040
void* DoCreateAccountMessage::Clone()
{
    return new DoCreateAccountMessage(*this);
}

// From src/Messaging/0x0061A0B0_DoCreateAccountMessage_InitType.cpp
// FUNCTION: 0x0061A0B0
void* DoCreateAccountMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x0061A0D0_DoCreateAccountMessage_GetName.cpp
// FUNCTION: 0x0061A0D0
void* DoCreateAccountMessage::GetName()
{
    static std::wstring s_name(L"DoCreateAccountMessage");
    return &s_name;
}
