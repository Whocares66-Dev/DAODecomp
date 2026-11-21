#include "../../include/ExitToStartMenuMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00717BC0_ExitToStartMenuMessage_GetType.cpp
// FUNCTION: 0x00717BC0
void* ExitToStartMenuMessage::GetType()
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

// From src/Messaging/0x00775670_ExitToStartMenuMessage_InitType.cpp
// FUNCTION: 0x00775670
void* ExitToStartMenuMessage::InitType()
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

// From src/Messaging/0x007791A0_ExitToStartMenuMessage_Create.cpp
// FUNCTION: 0x007791A0
void* ExitToStartMenuMessage::Create()
{
    return new ExitToStartMenuMessage();
}

// From src/Messaging/0x0077F5A0_ExitToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F5A0
void* ExitToStartMenuMessage::Clone()
{
    return new ExitToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F610_ExitToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F610
void* ExitToStartMenuMessage::GetName()
{
    static std::wstring s_name(L"ExitToStartMenuMessage");
    return &s_name;
}
