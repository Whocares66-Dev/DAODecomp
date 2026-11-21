#include "../../include/RequestTargetMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772580_RequestTargetMessage_GetType.cpp
// FUNCTION: 0x00772580
void* RequestTargetMessage::GetType()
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

// From src/Messaging/0x007725C0_RequestTargetMessage_InitType.cpp
// FUNCTION: 0x007725C0
void* RequestTargetMessage::InitType()
{
    if ((RequestTargetMessage::GetType::s_guard & 1) == 0) {
        RequestTargetMessage::GetType::s_guard = RequestTargetMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007760F0_RequestTargetMessage_Create.cpp
// FUNCTION: 0x007760F0
void* RequestTargetMessage::Create()
{
    return new RequestTargetMessage();
}

// From src/Messaging/0x0077B130_RequestTargetMessage_Clone.cpp
// FUNCTION: 0x0077B130
void* RequestTargetMessage::Clone()
{
    return new RequestTargetMessage(*this);
}

// From src/Messaging/0x0077B1A0_RequestTargetMessage_GetName.cpp
// FUNCTION: 0x0077B1A0
void* RequestTargetMessage::GetName()
{
    static std::wstring s_name(L"RequestTargetMessage");
    return &s_name;
}
