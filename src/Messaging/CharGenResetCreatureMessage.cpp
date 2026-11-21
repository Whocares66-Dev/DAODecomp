#include "../../include/CharGenResetCreatureMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007346E0_CharGenResetCreatureMessage_GetType.cpp
// FUNCTION: 0x007346E0
void* CharGenResetCreatureMessage::GetType()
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

// From src/Messaging/0x00734720_CharGenResetCreatureMessage_InitType.cpp
// FUNCTION: 0x00734720
void * CharGenResetCreatureMessage::InitType()
{
    if ((CharGenResetCreatureMessage::GetType::s_guard & 1) == 0) {
        CharGenResetCreatureMessage::GetType::s_guard = CharGenResetCreatureMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.name == (void*)-1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00734780_CharGenResetCreatureMessage_GetName.cpp
// FUNCTION: 0x00734780
void * CharGenResetCreatureMessage::GetName()
{
    static std::wstring s_name(L"CharGenResetCreatureMessage");
    return &s_name;
}

// From src/Messaging/0x00735B30_CharGenResetCreatureMessage_Create.cpp
// FUNCTION: 0x00735B30
void * CharGenResetCreatureMessage::Create()
{
    return new CharGenResetCreatureMessage();
}

// From src/Messaging/0x00736140_CharGenResetCreatureMessage_Clone.cpp
// FUNCTION: 0x00736140
void * CharGenResetCreatureMessage::Clone()
{
    return new CharGenResetCreatureMessage(*this);
}
