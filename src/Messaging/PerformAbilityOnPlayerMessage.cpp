#include "../../include/PerformAbilityOnPlayerMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00774F40_PerformAbilityOnPlayerMessage_GetType.cpp
// FUNCTION: 0x00774F40
void* PerformAbilityOnPlayerMessage::GetType()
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

// From src/Messaging/0x00774F80_PerformAbilityOnPlayerMessage_InitType.cpp
// FUNCTION: 0x00774F80
void* PerformAbilityOnPlayerMessage::InitType()
{
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0) {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778390_PerformAbilityOnPlayerMessage_Create.cpp
// FUNCTION: 0x00778390
void* PerformAbilityOnPlayerMessage::Create()
{
    return new PerformAbilityOnPlayerMessage();
}

// From src/Messaging/0x0077EB20_PerformAbilityOnPlayerMessage_Clone.cpp
// FUNCTION: 0x0077EB20
void* PerformAbilityOnPlayerMessage::Clone()
{
    return new PerformAbilityOnPlayerMessage(*this);
}

// From src/Messaging/0x0077EB90_PerformAbilityOnPlayerMessage_GetName.cpp
// FUNCTION: 0x0077EB90
void* PerformAbilityOnPlayerMessage::GetName()
{
    static std::wstring s_name(L"PerformAbilityOnPlayerMessage");
    return &s_name;
}
