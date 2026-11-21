#include "../../include/GUICursorMiddleButtonUpMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771E00_GUICursorMiddleButtonUpMessage_GetType.cpp
// FUNCTION: 0x00771E00
void* GUICursorMiddleButtonUpMessage::GetType()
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

// From src/Messaging/0x00771E40_GUICursorMiddleButtonUpMessage_InitType.cpp
// FUNCTION: 0x00771E40
void * GUICursorMiddleButtonUpMessage::InitType()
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

// From src/Messaging/0x00776FE0_GUICursorMiddleButtonUpMessage_Create.cpp
// FUNCTION: 0x00776FE0
void * GUICursorMiddleButtonUpMessage::Create()
{
    return new GUICursorMiddleButtonUpMessage();
}

// From src/Messaging/0x0077A6B0_GUICursorMiddleButtonUpMessage_Clone.cpp
// FUNCTION: 0x0077A6B0
void * GUICursorMiddleButtonUpMessage::Clone()
{
    return new GUICursorMiddleButtonUpMessage(*this);
}

// From src/Messaging/0x0077A720_GUICursorMiddleButtonUpMessage_GetName.cpp
// FUNCTION: 0x0077A720
void * GUICursorMiddleButtonUpMessage::GetName()
{
    static std::wstring s_name(L"GUICursorMiddleButtonUpMessage");
    return &s_name;
}

