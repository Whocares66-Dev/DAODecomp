#include "../../include/CharGenUploadInfoMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007352B0_CharGenUploadInfoMessage_GetType.cpp
// FUNCTION: 0x007352B0
void * CharGenUploadInfoMessage::GetType()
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

// From src/Messaging/0x007352F0_CharGenUploadInfoMessage_InitType.cpp
// FUNCTION: 0x007352F0
void * CharGenUploadInfoMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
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

// From src/Messaging/0x00735350_CharGenUploadInfoMessage_GetName.cpp
// FUNCTION: 0x00735350
void * CharGenUploadInfoMessage::GetName()
{
    static std::wstring s_name(L"CharGenUploadInfoMessage");
    return &s_name;
}

// From src/Messaging/0x00735F80_CharGenUploadInfoMessage_Create.cpp
// FUNCTION: 0x00735F80
Messages::Message * CharGenUploadInfoMessage::Create()
{
    return new CharGenUploadInfoMessage();
}

// From src/Messaging/0x007365A0_CharGenUploadInfoMessage_Clone.cpp
// FUNCTION: 0x007365A0
void * CharGenUploadInfoMessage::Clone()
{
    return new CharGenUploadInfoMessage(*this);
}
