#include "../../include/SelectCharacterMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773C70_SelectCharacterMessage_GetType.cpp
// FUNCTION: 0x00773C70
void* SelectCharacterMessage::GetType()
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

// From src/Messaging/0x00773CB0_SelectCharacterMessage_InitType.cpp
// FUNCTION: 0x00773CB0
void * SelectCharacterMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00776250_SelectCharacterMessage_Create.cpp
// FUNCTION: 0x00776250
void * SelectCharacterMessage::Create(void)
{
    return new SelectCharacterMessage();
}

// From src/Messaging/0x0077D1C0_SelectCharacterMessage_Clone.cpp
// FUNCTION: 0x0077D1C0
void * SelectCharacterMessage::Clone()
{
    return new SelectCharacterMessage(*this);
}

// From src/Messaging/0x0077D230_SelectCharacterMessage_GetName.cpp
// FUNCTION: 0x0077D230
void * SelectCharacterMessage::GetName()
{
    static std::wstring s_name(L"SelectCharacterMessage");
    return &s_name;
}
