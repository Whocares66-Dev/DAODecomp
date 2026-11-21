#include "../../include/DoCancelLoginMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00619610_DoCancelLoginMessage_Create.cpp
// FUNCTION: 0x00619610
void * __cdecl DoCancelLoginMessage::Create()
{
    return new DoCancelLoginMessage();
}

// From src/Messaging/0x00619DB0_DoCancelLoginMessage_GetType.cpp
// FUNCTION: 0x00619DB0
void* DoCancelLoginMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619DE0_DoCancelLoginMessage_Clone.cpp
// FUNCTION: 0x00619DE0
void* DoCancelLoginMessage::Clone()
{
    return new DoCancelLoginMessage(*this);
}

// From src/Messaging/0x00619E50_DoCancelLoginMessage_InitType.cpp
// FUNCTION: 0x00619E50
void* DoCancelLoginMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x00619E70_DoCancelLoginMessage_GetName.cpp
// FUNCTION: 0x00619E70
void * DoCancelLoginMessage::GetName()
{
    static std::wstring s_name(L"DoCancelLoginMessage");
    return &s_name;
}

