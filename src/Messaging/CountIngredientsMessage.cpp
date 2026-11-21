#include "../../include/CountIngredientsMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00725B30_CountIngredientsMessage_Create.cpp
// FUNCTION: 0x00725B30
void* CountIngredientsMessage::Create()
{
    return new CountIngredientsMessage();
}

// From src/Messaging/0x00725C10_CountIngredientsMessage_GetType.cpp
// FUNCTION: 0x00725C10
void* CountIngredientsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725C40_CountIngredientsMessage_Clone.cpp
// FUNCTION: 0x00725C40
void* CountIngredientsMessage::Clone()
{
    return new CountIngredientsMessage(*this);
}

// From src/Messaging/0x00725CB0_CountIngredientsMessage_InitType.cpp
// FUNCTION: 0x00725CB0
void* CountIngredientsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)0x1;
}

// From src/Messaging/0x00725CD0_CountIngredientsMessage_GetName.cpp
// FUNCTION: 0x00725CD0
void* CountIngredientsMessage::GetName()
{
    static std::wstring s_name(L"CountIngredientsMessage");
    return &s_name;
}
