#include "../../include/CycleFullScreenGUIRightMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C331E8;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x007730B0_CycleFullScreenGUIRightMessage_GetType.cpp
// FUNCTION: 0x007730B0
void* CycleFullScreenGUIRightMessage::GetType()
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

// From src/Messaging/0x007730F0_CycleFullScreenGUIRightMessage_InitType.cpp
// FUNCTION: 0x007730F0
void* CycleFullScreenGUIRightMessage::InitType()
{
    if ((DAT_00C331E8 & 1) == 0) {
        DAT_00C331E8 = DAT_00C331E8 | 1;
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

// From src/Messaging/0x00777A80_CycleFullScreenGUIRightMessage_Create.cpp
// FUNCTION: 0x00777A80
void* CycleFullScreenGUIRightMessage::Create()
{
    return new CycleFullScreenGUIRightMessage();
}

// From src/Messaging/0x0077BF40_CycleFullScreenGUIRightMessage_Clone.cpp
// FUNCTION: 0x0077BF40
void* CycleFullScreenGUIRightMessage::Clone()
{
    return new CycleFullScreenGUIRightMessage(*this);
}

// From src/Messaging/0x0077BFB0_CycleFullScreenGUIRightMessage_GetName.cpp
// FUNCTION: 0x0077BFB0
void* CycleFullScreenGUIRightMessage::GetName()
{
    static std::wstring s_name(L"CycleFullScreenGUIRightMessage");
    return &s_name;
}
