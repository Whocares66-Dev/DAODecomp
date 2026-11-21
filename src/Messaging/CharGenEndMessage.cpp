#include "../../include/CharGenEndMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

void* operator_new(unsigned int size);

// From src/Messaging/0x007FC080_CharGenEndMessage_GetType.cpp
// FUNCTION: 0x007FC080
void* CharGenEndMessage::GetType()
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

// From src/Messaging/0x007FC0C0_CharGenEndMessage_InitType.cpp
// FUNCTION: 0x007FC0C0
void* CharGenEndMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x007FC160_CharGenEndMessage_GetName.cpp
// FUNCTION: 0x007FC160
void* CharGenEndMessage::GetName()
{
    static std::wstring s_name(L"CharGenEndMessage");
    return &s_name;
}

// From src/Messaging/0x007FC630_CharGenEndMessage_Create.cpp
// FUNCTION: 0x007FC630
void* CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}

// From src/Messaging/0x007FC8A0_CharGenEndMessage_Clone.cpp
// FUNCTION: 0x007FC8A0
void* CharGenEndMessage::Clone()
{
    return new CharGenEndMessage(*this);
}
