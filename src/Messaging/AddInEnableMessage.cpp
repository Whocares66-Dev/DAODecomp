#include "../../include/AddInEnableMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00722B10_AddInEnableMessage_Create.cpp
// FUNCTION: 0x00722B10
void* AddInEnableMessage::Create()
{
    return new AddInEnableMessage();
}

// From src/Messaging/0x00722F30_AddInEnableMessage_GetType.cpp
// FUNCTION: 0x00722F30
void* AddInEnableMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00722F60_AddInEnableMessage_Clone.cpp
// FUNCTION: 0x00722F60
void* AddInEnableMessage::Clone()
{
    return new AddInEnableMessage(*this);
}

// From src/Messaging/0x00722FD0_AddInEnableMessage_InitType.cpp
// FUNCTION: 0x00722FD0
void* AddInEnableMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00722FF0_AddInEnableMessage_GetName.cpp
// FUNCTION: 0x00722FF0
void* AddInEnableMessage::GetName()
{
    static std::wstring s_name(L"AddInEnableMessage");
    return &s_name;
}
