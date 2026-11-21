#include "../../include/IsValidTargetMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C37A94;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772760_IsValidTargetMessage_GetType.cpp
// FUNCTION: 0x00772760
void* IsValidTargetMessage::GetType()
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

// From src/Messaging/0x007727A0_IsValidTargetMessage_InitType.cpp
// FUNCTION: 0x007727A0
void* IsValidTargetMessage::InitType()
{
    if ((DAT_00C37A94 & 1) == 0) {
        DAT_00C37A94 = DAT_00C37A94 | 1;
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

// From src/Messaging/0x007775E0_IsValidTargetMessage_Create.cpp
// FUNCTION: 0x007775E0
void* IsValidTargetMessage::Create()
{
    return new IsValidTargetMessage();
}

// From src/Messaging/0x0077B3E0_IsValidTargetMessage_Clone.cpp
// FUNCTION: 0x0077B3E0
void* IsValidTargetMessage::Clone()
{
    return new IsValidTargetMessage(*this);
}

// From src/Messaging/0x0077B450_IsValidTargetMessage_GetName.cpp
// FUNCTION: 0x0077B450
void* IsValidTargetMessage::GetName()
{
    static std::wstring s_name(L"IsValidTargetMessage");
    return &s_name;
}
