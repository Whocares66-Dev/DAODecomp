#include "../../include/GUICursorMiddleButtonDownMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C31374;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00771D60_GUICursorMiddleButtonDownMessage_GetType.cpp
// FUNCTION: 0x00771D60
void* GUICursorMiddleButtonDownMessage::GetType()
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

// From src/Messaging/0x00771DA0_GUICursorMiddleButtonDownMessage_InitType.cpp
// FUNCTION: 0x00771DA0
void * GUICursorMiddleButtonDownMessage::InitType()
{
    if ((DAT_00C31374 & 1) == 0) {
        DAT_00C31374 = DAT_00C31374 | 1;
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

// From src/Messaging/0x00776F80_GUICursorMiddleButtonDownMessage_Create.cpp
// FUNCTION: 0x00776F80
Messages::Message * GUICursorMiddleButtonDownMessage::Create()
{
    return new GUICursorMiddleButtonDownMessage();
}

// From src/Messaging/0x0077A5D0_GUICursorMiddleButtonDownMessage_Clone.cpp
// FUNCTION: 0x0077A5D0
void * GUICursorMiddleButtonDownMessage::Clone()
{
    return new GUICursorMiddleButtonDownMessage(*this);
}

// From src/Messaging/0x0077A640_GUICursorMiddleButtonDownMessage_GetName.cpp
// FUNCTION: 0x0077A640
void * GUICursorMiddleButtonDownMessage::GetName()
{
    static std::wstring s_name(L"GUICursorMiddleButtonDownMessage");
    return &s_name;
}
