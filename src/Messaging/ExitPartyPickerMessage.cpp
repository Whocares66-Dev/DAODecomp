#include "../../include/ExitPartyPickerMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007654F0_ExitPartyPickerMessage_GetType.cpp
// FUNCTION: 0x007654F0
void* ExitPartyPickerMessage::GetType()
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

// From src/Messaging/0x00765530_ExitPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00765530
void * ExitPartyPickerMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x00765A30_ExitPartyPickerMessage_Clone.cpp
// FUNCTION: 0x00765A30
void * ExitPartyPickerMessage::Clone()
{
    return new ExitPartyPickerMessage(*this);
}

// From src/Messaging/0x00765AA0_ExitPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00765AA0
void * ExitPartyPickerMessage::GetName()
{
    static std::wstring s_name(L"ExitPartyPickerMessage");
    return &s_name;
}

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
void * ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}
