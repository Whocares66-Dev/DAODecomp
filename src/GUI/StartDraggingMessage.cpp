#include "../../include/GUI/StartDraggingMessage.h"

namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00607EA0_GUI_StartDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607EA0
void* GUI::StartDraggingMessage::CreateDefault()
{
    StartDraggingMessage* p = new StartDraggingMessage();
    if (p) {
    }
    return p;
}

// From src/GUI/0x0060A0A0_GUI_StartDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A0A0
__forceinline void* GUI::StartDraggingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A0D0_GUI_StartDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A0D0
void* GUI::StartDraggingMessage::Clone()
{
    return new StartDraggingMessage(*this);
}

// From src/GUI/0x0060A140_GUI_StartDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A140
void GUI::StartDraggingMessage::InitType()
{
    StartDraggingMessage::GetType();
}

// From src/GUI/0x0060A160_GUI_StartDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A160
void* GUI::StartDraggingMessage::GetName()
{
    static std::wstring s_name(L"StartDraggingMessage");
    return &s_name;
}


