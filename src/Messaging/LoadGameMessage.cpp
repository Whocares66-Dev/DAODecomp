#include "../../include/LoadGameMessage.h"

unsigned int Messages::GameMessage::GetType::s_guard;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x006169F0_LoadGameMessage_GetType.cpp
// FUNCTION: 0x006169F0
void* LoadGameMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00616A30_LoadGameMessage_InitType.cpp
// FUNCTION: 0x00616A30
void * LoadGameMessage::InitType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0) {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00616B10_LoadGameMessage_Clone.cpp
// FUNCTION: 0x00616B10
void * LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}

// From src/Messaging/0x00616B80_LoadGameMessage_GetName.cpp
// FUNCTION: 0x00616B80
void * LoadGameMessage::GetName()
{
    static std::wstring s_name(L"LoadGameMessage");
    return &s_name;
}

// From src/Messaging/0x00777BD0_LoadGameMessage_Create.cpp
// FUNCTION: 0x00777BD0
void * LoadGameMessage::Create()
{
    return new LoadGameMessage();
}
