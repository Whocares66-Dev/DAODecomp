#include "../../include/CommitOptionsMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00413E50_CommitOptionsMessage_GetType.cpp
// FUNCTION: 0x00413E50
void* CommitOptionsMessage::GetType()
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

// From src/Messaging/0x00413E90_CommitOptionsMessage_InitType.cpp
// FUNCTION: 0x00413E90
void* CommitOptionsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0)) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x004141E0_CommitOptionsMessage_Clone.cpp
// FUNCTION: 0x004141E0
void * CommitOptionsMessage::Clone()
{
    return new CommitOptionsMessage(*this);
}

// From src/Messaging/0x00414250_CommitOptionsMessage_GetName.cpp
// FUNCTION: 0x00414250
void * CommitOptionsMessage::GetName()
{
    static std::wstring s_name(L"CommitOptionsMessage");
    return &s_name;
}

// From src/Messaging/0x007792D0_CommitOptionsMessage_Create.cpp
// FUNCTION: 0x007792D0
void * CommitOptionsMessage::Create()
{
    return new CommitOptionsMessage();
}
