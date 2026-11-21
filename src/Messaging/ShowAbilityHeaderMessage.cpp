#include "../../include/ShowAbilityHeaderMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();

};
}

void* operator_new(unsigned int size);

// From src/Messaging/0x00775A50_ShowAbilityHeaderMessage_GetType.cpp
// FUNCTION: 0x00775A50
void* ShowAbilityHeaderMessage::GetType()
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

// From src/Messaging/0x00775A90_ShowAbilityHeaderMessage_InitType.cpp
// FUNCTION: 0x00775A90
void* ShowAbilityHeaderMessage::InitType()
{
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0) {
        ShowAbilityHeaderMessage::GetType::s_guard = ShowAbilityHeaderMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00779990_ShowAbilityHeaderMessage_Create.cpp
// FUNCTION: 0x00779990
void* ShowAbilityHeaderMessage::Create()
{
    return new ShowAbilityHeaderMessage();
}

// From src/Messaging/0x0077FA20_ShowAbilityHeaderMessage_Clone.cpp
// FUNCTION: 0x0077FA20
void * ShowAbilityHeaderMessage::Clone()
{
    return new ShowAbilityHeaderMessage(*this);
}

// From src/Messaging/0x0077FA90_ShowAbilityHeaderMessage_GetName.cpp
// FUNCTION: 0x0077FA90
void * ShowAbilityHeaderMessage::GetName()
{
    static std::wstring s_name(L"ShowAbilityHeaderMessage");
    return &s_name;
}
