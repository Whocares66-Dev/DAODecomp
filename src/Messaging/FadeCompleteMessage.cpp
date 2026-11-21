#include "../../include/FadeCompleteMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007282B0_FadeCompleteMessage_GetType.cpp
// FUNCTION: 0x007282B0
void* FadeCompleteMessage::GetType()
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

// From src/Messaging/0x007282F0_FadeCompleteMessage_InitType.cpp
// FUNCTION: 0x007282F0
void * FadeCompleteMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (((int)s_classInfo.name == -1) && ((DAT_00C1D264 & 1) == 0)) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00728350_FadeCompleteMessage_GetName.cpp
// FUNCTION: 0x00728350
void * FadeCompleteMessage::GetName()
{
    static std::wstring s_name(L"FadeCompleteMessage");
    return &s_name;
}

// From src/Messaging/0x00728460_FadeCompleteMessage_Create.cpp
// FUNCTION: 0x00728460
void * FadeCompleteMessage::Create()
{
    return new FadeCompleteMessage();
}

// From src/Messaging/0x007284C0_FadeCompleteMessage_Clone.cpp
// FUNCTION: 0x007284C0
void * FadeCompleteMessage::Clone()
{
    return new FadeCompleteMessage(*this);
}
