#include "../../include/DropItemMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0069E360_DropItemMessage_GetType.cpp
// FUNCTION: 0x0069E360
void* DropItemMessage::GetType()
{
    if ((DropItemMessage::GetType::s_guard & 1) == 0) {
        DropItemMessage::GetType::s_guard = DropItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007737C0_DropItemMessage_InitType.cpp
// FUNCTION: 0x007737C0
void* DropItemMessage::InitType()
{
    if ((DropItemMessage::GetType::s_guard & 1) == 0) {
        DropItemMessage::GetType::s_guard = DropItemMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778970_DropItemMessage_Create.cpp
// FUNCTION: 0x00778970
void* DropItemMessage::Create()
{
    DropItemMessage* p = new DropItemMessage();
    return p;
}

// From src/Messaging/0x0077CAB0_DropItemMessage_Clone.cpp
// FUNCTION: 0x0077CAB0
void * DropItemMessage::Clone()
{
    DropItemMessage* p = new DropItemMessage(*this);
    return p;
}

// From src/Messaging/0x0077CB20_DropItemMessage_GetName.cpp
// FUNCTION: 0x0077CB20
void * DropItemMessage::GetName()
{
    static std::wstring s_name(L"DropItemMessage");
    return &s_name;
}
