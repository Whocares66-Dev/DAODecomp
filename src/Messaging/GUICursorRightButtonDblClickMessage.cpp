#include "../../include/GUICursorRightButtonDblClickMessage.h"

extern unsigned int DAT_00C1D264;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772080_GUICursorRightButtonDblClickMessage_GetType.cpp
// FUNCTION: 0x00772080
void* GUICursorRightButtonDblClickMessage::GetType()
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

// From src/Messaging/0x007720C0_GUICursorRightButtonDblClickMessage_InitType.cpp
// FUNCTION: 0x007720C0
void* GUICursorRightButtonDblClickMessage::InitType()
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

// From src/Messaging/0x00777160_GUICursorRightButtonDblClickMessage_Create.cpp
// FUNCTION: 0x00777160
void * GUICursorRightButtonDblClickMessage::Create()
{
    return new GUICursorRightButtonDblClickMessage();
}

// From src/Messaging/0x0077AA30_GUICursorRightButtonDblClickMessage_Clone.cpp
// FUNCTION: 0x0077AA30
void * GUICursorRightButtonDblClickMessage::Clone()
{
    return new GUICursorRightButtonDblClickMessage(*this);
}

// From src/Messaging/0x0077AAA0_GUICursorRightButtonDblClickMessage_GetName.cpp
// FUNCTION: 0x0077AAA0
void * GUICursorRightButtonDblClickMessage::GetName()
{
    static std::wstring s_name(L"GUICursorRightButtonDblClickMessage");
    return &s_name;
}
