#include "../../include/UserTogglePauseMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C34678;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0063FE90_UserTogglePauseMessage_GetType.cpp
// FUNCTION: 0x0063FE90
void* UserTogglePauseMessage::GetType()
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

// From src/Messaging/0x007748A0_UserTogglePauseMessage_InitType.cpp
// FUNCTION: 0x007748A0
void * UserTogglePauseMessage::InitType()
{
    if ((DAT_00C34678 & 1) == 0) {
        DAT_00C34678 = DAT_00C34678 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00778730_UserTogglePauseMessage_Create.cpp
// FUNCTION: 0x00778730
void * UserTogglePauseMessage::Create()
{
    return new UserTogglePauseMessage();
}

// From src/Messaging/0x0077E180_UserTogglePauseMessage_Clone.cpp
// FUNCTION: 0x0077E180
void * UserTogglePauseMessage::Clone()
{
    return new UserTogglePauseMessage(*this);
}

// From src/Messaging/0x0077E1F0_UserTogglePauseMessage_GetName.cpp
// FUNCTION: 0x0077E1F0
void * UserTogglePauseMessage::GetName()
{
    static std::wstring s_name(L"UserTogglePauseMessage");
    return &s_name;
}
