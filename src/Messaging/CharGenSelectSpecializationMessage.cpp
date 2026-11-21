#include "../../include/CharGenSelectSpecializationMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();

};
}

extern unsigned int DAT_00C36A4C;

// From src/Messaging/0x00734B80_CharGenSelectSpecializationMessage_GetType.cpp
// FUNCTION: 0x00734B80
void* CharGenSelectSpecializationMessage::GetType()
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

// From src/Messaging/0x00734BC0_CharGenSelectSpecializationMessage_InitType.cpp
// FUNCTION: 0x00734BC0
void* CharGenSelectSpecializationMessage::InitType()
{
    if ((DAT_00C36A4C & 1) == 0) {
        DAT_00C36A4C = DAT_00C36A4C | 1;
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

// From src/Messaging/0x00734C20_CharGenSelectSpecializationMessage_GetName.cpp
// FUNCTION: 0x00734C20
void* CharGenSelectSpecializationMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectSpecializationMessage");
    return &s_name;
}

// From src/Messaging/0x00735D10_CharGenSelectSpecializationMessage_Create.cpp
// FUNCTION: 0x00735D10
void* CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}

// From src/Messaging/0x00736330_CharGenSelectSpecializationMessage_Clone.cpp
// FUNCTION: 0x00736330
void* CharGenSelectSpecializationMessage::Clone()
{
    return new CharGenSelectSpecializationMessage(*this);
}
