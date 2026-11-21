#include "../../include/HideFloatyMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
};
}

// From src/Messaging/0x007750F0_HideFloatyMessage_GetType.cpp
// FUNCTION: 0x007750F0
void* HideFloatyMessage::GetType()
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

// From src/Messaging/0x00775130_HideFloatyMessage_InitType.cpp
// FUNCTION: 0x00775130
void * HideFloatyMessage::InitType()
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

// From src/Messaging/0x00778CE0_HideFloatyMessage_Create.cpp
// FUNCTION: 0x00778CE0
void * HideFloatyMessage::Create()
{
    return new HideFloatyMessage();
}

// From src/Messaging/0x0077ECE0_HideFloatyMessage_Clone.cpp
// FUNCTION: 0x0077ECE0
void * HideFloatyMessage::Clone()
{
    return new HideFloatyMessage(*this);
}

// From src/Messaging/0x0077ED50_HideFloatyMessage_GetName.cpp
// FUNCTION: 0x0077ED50
void * HideFloatyMessage::GetName()
{
    static std::wstring s_name(L"HideFloatyMessage");
    return &s_name;
}
