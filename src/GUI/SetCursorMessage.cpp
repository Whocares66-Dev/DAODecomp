#include "GUI/SetCursorMessage.h"

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};
unsigned int GUI::SetCursorMessage::GetType::s_guard;

// From src/GUI/0x00525440_GUI_SetCursorMessage_SetCursorMessage.cpp
// FUNCTION: 0x00525440
GUI::SetCursorMessage::SetCursorMessage()
{
}

// From
// src/GUI/0x005254A0_GUI_SetCursorMessage_SetCursorMessage_constSetCursorMessage.cpp
// FUNCTION: 0x005254A0
GUI::SetCursorMessage::SetCursorMessage(const SetCursorMessage &other) : Messages::Message(other), text(other.text)
{
}

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
void *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}

// From src/GUI/0x00525E30_GUI_SetCursorMessage_GetType.cpp
// FUNCTION: 0x00525E30
void *GUI::SetCursorMessage::GetType()
{
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0)
    {
        GUI::SetCursorMessage::GetType::s_guard = GUI::SetCursorMessage::GetType::s_guard | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}

// From src/GUI/0x00525E60_GUI_SetCursorMessage_Clone.cpp
// FUNCTION: 0x00525E60
void *GUI::SetCursorMessage::Clone()
{
    return new SetCursorMessage(*this);
}

// From src/GUI/0x00525ED0_GUI_SetCursorMessage_InitType.cpp
// FUNCTION: 0x00525ED0
void GUI::SetCursorMessage::InitType()
{
    if ((GUI::SetCursorMessage::GetType::s_guard & 1) == 0)
    {
        GUI::SetCursorMessage::GetType::s_guard = GUI::SetCursorMessage::GetType::s_guard | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
