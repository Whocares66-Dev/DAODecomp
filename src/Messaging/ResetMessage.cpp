#include "../../include/ResetMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007FC430_ResetMessage_GetType.cpp
// FUNCTION: 0x007FC430
void* ResetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FC470_ResetMessage_InitType.cpp
// FUNCTION: 0x007FC470
void* ResetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x007FC4D0_ResetMessage_GetName.cpp
// FUNCTION: 0x007FC4D0
void* ResetMessage::GetName()
{
    static std::wstring s_name(L"ResetMessage");
    return &s_name;
}

// From src/Messaging/0x007FC5D0_ResetMessage_Create.cpp
// FUNCTION: 0x007FC5D0
void* ResetMessage::Create()
{
    return new ResetMessage();
}

// From src/Messaging/0x007FCA20_ResetMessage_Clone.cpp
// FUNCTION: 0x007FCA20
void* ResetMessage::Clone()
{
    return new ResetMessage(*this);
}
