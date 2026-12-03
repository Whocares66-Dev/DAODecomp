// The original translation unit of the object 0x005256E0..0x00525830 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/RunClientScriptMessage.h"

#include "GUI/RunScriptMessage.h"

#include "GUI/SetCursorMessage.h"

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};

unsigned int GUI::SetCursorMessage::GetType::s_guard;

// From src/GUI/0x005256E0_GUI_RunClientScriptMessage_CreateDefault.cpp
// FUNCTION: 0x005256E0
void *GUI::RunClientScriptMessage::Create()
{
    return new RunClientScriptMessage();
}

// From src/GUI/0x00525750_GUI_RunScriptMessage_CreateDefault.cpp
// FUNCTION: 0x00525750
void *GUI::RunScriptMessage::Create()
{
    return new RunScriptMessage();
}

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
void *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}
