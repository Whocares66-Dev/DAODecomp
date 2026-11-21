#include "../../include/SkipCutsceneMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

// From src/Messaging/0x00775290_SkipCutsceneMessage_GetType.cpp
// FUNCTION: 0x00775290
void* SkipCutsceneMessage::GetType()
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

// From src/Messaging/0x007752D0_SkipCutsceneMessage_InitType.cpp
// FUNCTION: 0x007752D0
void * SkipCutsceneMessage::InitType()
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

// From src/Messaging/0x00778E20_SkipCutsceneMessage_Create.cpp
// FUNCTION: 0x00778E20
Messages::Message* SkipCutsceneMessage::Create()
{
    return new SkipCutsceneMessage();
}

// From src/Messaging/0x0077EF80_SkipCutsceneMessage_Clone.cpp
// FUNCTION: 0x0077EF80
void * SkipCutsceneMessage::Clone()
{
    return new SkipCutsceneMessage(*this);
}

// From src/Messaging/0x0077EFF0_SkipCutsceneMessage_GetName.cpp
// FUNCTION: 0x0077EFF0
void* SkipCutsceneMessage::GetName()
{
    static std::wstring s_name(L"SkipCutsceneMessage");
    return &s_name;
}
