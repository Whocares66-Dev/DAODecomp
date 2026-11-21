#include "../../include/CharGenSelectBackgroundMessage.h"

extern unsigned int DAT_00C1D264;

namespace std { struct wstring { wstring(const wchar_t* s); ~wstring(); }; }

// From src/Messaging/0x00734C90_CharGenSelectBackgroundMessage_CharGenSelectBackgroundMessage.cpp
// FUNCTION: 0x00734C90
inline CharGenSelectBackgroundMessage::CharGenSelectBackgroundMessage()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}

// From src/Messaging/0x00734CB0_CharGenSelectBackgroundMessage_GetType.cpp
// FUNCTION: 0x00734CB0
void* CharGenSelectBackgroundMessage::GetType()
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

// From src/Messaging/0x00734CF0_CharGenSelectBackgroundMessage_InitType.cpp
// FUNCTION: 0x00734CF0
void* CharGenSelectBackgroundMessage::InitType()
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

// From src/Messaging/0x00734DA0_CharGenSelectBackgroundMessage_GetName.cpp
// FUNCTION: 0x00734DA0
void * CharGenSelectBackgroundMessage::GetName()
{
    static std::wstring s_name(L"CharGenSelectBackgroundMessage");
    return &s_name;
}

// From src/Messaging/0x00735D90_CharGenSelectBackgroundMessage_Create.cpp
// FUNCTION: 0x00735D90
void* CharGenSelectBackgroundMessage::Create()
{
    CharGenSelectBackgroundMessage* p = new CharGenSelectBackgroundMessage();
    return p;
}

// From src/Messaging/0x007363B0_CharGenSelectBackgroundMessage_Clone.cpp
// FUNCTION: 0x007363B0
void * CharGenSelectBackgroundMessage::Clone()
{
    return new CharGenSelectBackgroundMessage(*this);
}


