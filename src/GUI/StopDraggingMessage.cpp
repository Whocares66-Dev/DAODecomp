#include "GUI/StopDraggingMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::StopDraggingMessage::s_classInfo = {-1, 0};
unsigned int GUI::StopDraggingMessage::GetType::s_guard;

// From src/GUI/0x00607F10_GUI_StopDraggingMessage_CreateDefault.cpp
// FUNCTION: 0x00607F10
void *GUI::StopDraggingMessage::Create()
{
    return new StopDraggingMessage();
}

// From src/GUI/0x0060A1D0_GUI_StopDraggingMessage_GetType.cpp
// FUNCTION: 0x0060A1D0
void *GUI::StopDraggingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x0060A200_GUI_StopDraggingMessage_Clone.cpp
// FUNCTION: 0x0060A200
void *GUI::StopDraggingMessage::Clone()
{
    return new StopDraggingMessage(*this);
}

// From src/GUI/0x0060A270_GUI_StopDraggingMessage_InitType.cpp
// FUNCTION: 0x0060A270
void GUI::StopDraggingMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x0060A290_GUI_StopDraggingMessage_GetName.cpp
// FUNCTION: 0x0060A290
void *GUI::StopDraggingMessage::GetName()
{
    static ECBase::ECString s_name(L"StopDraggingMessage");
    return &s_name;
}
