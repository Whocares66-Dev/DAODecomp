#include "../../include/ToggleMainInterfaceMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772DF0_ToggleMainInterfaceMessage_GetType.cpp
// FUNCTION: 0x00772DF0
void* ToggleMainInterfaceMessage::GetType()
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

// From src/Messaging/0x00772E30_ToggleMainInterfaceMessage_InitType.cpp
// FUNCTION: 0x00772E30
void * ToggleMainInterfaceMessage::InitType()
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

// From src/Messaging/0x00777800_ToggleMainInterfaceMessage_Create.cpp
// FUNCTION: 0x00777800
void * ToggleMainInterfaceMessage::Create()
{
    return new ToggleMainInterfaceMessage();
}

// From src/Messaging/0x0077BBC0_ToggleMainInterfaceMessage_Clone.cpp
// FUNCTION: 0x0077BBC0
void * ToggleMainInterfaceMessage::Clone()
{
    return new ToggleMainInterfaceMessage(*this);
}

// From src/Messaging/0x0077BC30_ToggleMainInterfaceMessage_GetName.cpp
// FUNCTION: 0x0077BC30
void * ToggleMainInterfaceMessage::GetName()
{
    static std::wstring s_name(L"ToggleMainInterfaceMessage");
    return &s_name;
}
