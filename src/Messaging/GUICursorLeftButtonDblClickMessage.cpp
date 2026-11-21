#include "../../include/GUICursorLeftButtonDblClickMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C31370;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771CC0_GUICursorLeftButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00771CC0
void* GUICursorLeftButtonDblClickMessage::GetType()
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

// From src/Messaging/0x00771D00_GUICursorLeftButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x00771D00
void* GUICursorLeftButtonDblClickMessage::InitType()
{
    if ((DAT_00C31370 & 1) == 0) {
        DAT_00C31370 = DAT_00C31370 | 1;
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

// From src/Messaging/0x00776F20_GUICursorLeftButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00776F20
Messages::Message* GUICursorLeftButtonDblClickMessage::Create()
{
    return new GUICursorLeftButtonDblClickMessage();
}

// From src/Messaging/0x0077A4F0_GUICursorLeftButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077A4F0
void* GUICursorLeftButtonDblClickMessage::Clone()
{
    return new GUICursorLeftButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077A560_GUICursorLeftButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077A560
void* GUICursorLeftButtonDblClickMessage::GetName()
{
    static std::wstring s_name(L"GUICursorLeftButtonDblClickMessage");
    return &s_name;
}
