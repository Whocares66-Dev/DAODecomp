#include "../../include/CharGenSaveInfoMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl atexit(void (__cdecl *func)(void));

// From src/Messaging/0x007353C0_CharGenSaveInfoMessage_GetType.cpp
// FUNCTION: 0x007353C0
void * CharGenSaveInfoMessage::GetType()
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

// From src/Messaging/0x00735400_CharGenSaveInfoMessage_InitType.cpp
// FUNCTION: 0x00735400
void * CharGenSaveInfoMessage::InitType()
{
    if ((CharGenSaveInfoMessage::GetType::s_guard & 1) == 0) {
        CharGenSaveInfoMessage::GetType::s_guard = CharGenSaveInfoMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00735460_CharGenSaveInfoMessage_GetName.cpp
// FUNCTION: 0x00735460
void * CharGenSaveInfoMessage::GetName()
{
    static std::wstring s_name(L"CharGenSaveInfoMessage");
    return &s_name;
}

// From src/Messaging/0x00735FE0_CharGenSaveInfoMessage_Create.cpp
// FUNCTION: 0x00735FE0
Messages::Message * CharGenSaveInfoMessage::Create()
{
    return new CharGenSaveInfoMessage();
}

// From src/Messaging/0x00736610_CharGenSaveInfoMessage_Clone.cpp
// FUNCTION: 0x00736610
void * CharGenSaveInfoMessage::Clone()
{
    return new CharGenSaveInfoMessage(*this);
}
