#include "../../include/ViewTOSMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00619900_ViewTOSMessage_Create.cpp
// FUNCTION: 0x00619900
void * __cdecl ViewTOSMessage::Create()
{
    return new ViewTOSMessage();
}

// From src/Messaging/0x0061A270_ViewTOSMessage_GetType.cpp
// FUNCTION: 0x0061A270
void* ViewTOSMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0061A2A0_ViewTOSMessage_Clone.cpp
// FUNCTION: 0x0061A2A0
void * ViewTOSMessage::Clone()
{
    return new ViewTOSMessage(*this);
}

// From src/Messaging/0x0061A310_ViewTOSMessage_InitType.cpp
// FUNCTION: 0x0061A310
void* ViewTOSMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x0061A330_ViewTOSMessage_GetName.cpp
// FUNCTION: 0x0061A330
void * ViewTOSMessage::GetName()
{
    static std::wstring s_name(L"ViewTOSMessage");
    return &s_name;
}

