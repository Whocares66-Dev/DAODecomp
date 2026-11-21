#include "../../include/PartyBackpackChangedMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00729030_PartyBackpackChangedMessage_GetType.cpp
// FUNCTION: 0x00729030
void* PartyBackpackChangedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00729060_PartyBackpackChangedMessage_Clone.cpp
// FUNCTION: 0x00729060
void* PartyBackpackChangedMessage::Clone()
{
    return new PartyBackpackChangedMessage(*this);
}

// From src/Messaging/0x007290D0_PartyBackpackChangedMessage_InitType.cpp
// FUNCTION: 0x007290D0
void* PartyBackpackChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x007290F0_PartyBackpackChangedMessage_GetName.cpp
// FUNCTION: 0x007290F0
void* PartyBackpackChangedMessage::GetName()
{
    static std::wstring s_name(L"PartyBackpackChangedMessage");
    return &s_name;
}

// From src/Messaging/0x007306D0_PartyBackpackChangedMessage_Create.cpp
// FUNCTION: 0x007306D0
void* PartyBackpackChangedMessage::Create()
{
    return new PartyBackpackChangedMessage();
}
