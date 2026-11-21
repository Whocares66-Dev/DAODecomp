#include "../../include/SetBackpackSortMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00730950_SetBackpackSortMessage_Create.cpp
// FUNCTION: 0x00730950
void* SetBackpackSortMessage::Create()
{
    return new SetBackpackSortMessage();
}

// From src/Messaging/0x00730D60_SetBackpackSortMessage_GetType.cpp
// FUNCTION: 0x00730D60
void* SetBackpackSortMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730D90_SetBackpackSortMessage_Clone.cpp
// FUNCTION: 0x00730D90
void* SetBackpackSortMessage::Clone()
{
    return new SetBackpackSortMessage(*this);
}

// From src/Messaging/0x00730E00_SetBackpackSortMessage_InitType.cpp
// FUNCTION: 0x00730E00
void* SetBackpackSortMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}

// From src/Messaging/0x00730E20_SetBackpackSortMessage_GetName.cpp
// FUNCTION: 0x00730E20
void* SetBackpackSortMessage::GetName()
{
    static std::wstring s_name(L"SetBackpackSortMessage");
    return &s_name;
}
