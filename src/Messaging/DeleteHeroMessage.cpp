#include "../../include/DeleteHeroMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00773450_DeleteHeroMessage_GetType.cpp
// FUNCTION: 0x00773450
void* DeleteHeroMessage::GetType()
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

// From src/Messaging/0x00773490_DeleteHeroMessage_InitType.cpp
// FUNCTION: 0x00773490
void * DeleteHeroMessage::InitType()
{
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0) {
        DeleteHeroMessage::GetType::s_guard = DeleteHeroMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00777F40_DeleteHeroMessage_Create.cpp
// FUNCTION: 0x00777F40
void * DeleteHeroMessage::Create(void)
{
    return new DeleteHeroMessage();
}

// From src/Messaging/0x0077C560_DeleteHeroMessage_Clone.cpp
// FUNCTION: 0x0077C560
void * DeleteHeroMessage::Clone()
{
    return new DeleteHeroMessage(*this);
}

// From src/Messaging/0x0077C5D0_DeleteHeroMessage_GetName.cpp
// FUNCTION: 0x0077C5D0
void * DeleteHeroMessage::GetName()
{
    static std::wstring s_name(L"DeleteHeroMessage");
    return &s_name;
}
