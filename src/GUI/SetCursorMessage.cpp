// The original translation unit of the object 0x00525440..0x00525590 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/SetCursorMessage.h"

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"

extern ECBase::ECString g_emptyString;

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

// From src/GUI/0x00525510_GUI_PrintToConsoleMessage_Create.cpp
// FUNCTION: 0x00525510
void *GUI::PrintToConsoleMessage::Create()
{
    return new GUI::PrintToConsoleMessage(g_emptyString, 2, 5.0f);
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void GUI::SetCursorMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&text);
}
