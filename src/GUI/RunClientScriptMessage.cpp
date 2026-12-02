// The original translation unit of the object 0x005252A0..0x00525440 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/RunClientScriptMessage.h"

#include "GUI/RunScriptMessage.h"

// From src/GUI/0x005252A0_GUI_RunClientScriptMessage_RunClientScriptMessage.cpp
// FUNCTION: 0x005252A0
GUI::RunClientScriptMessage::RunClientScriptMessage()
{
}

// From
// src/GUI/0x00525300_GUI_RunClientScriptMessage_RunClientScriptMessage_constRunClientScriptMessage.cpp
// FUNCTION: 0x00525300
GUI::RunClientScriptMessage::RunClientScriptMessage(const RunClientScriptMessage &other)
    : GUI::GUIMessage(other), name(other.name)
{
}

// From src/GUI/0x00525370_GUI_RunScriptMessage_RunScriptMessage.cpp
// FUNCTION: 0x00525370
GUI::RunScriptMessage::RunScriptMessage()
{
}

// From
// src/GUI/0x005253D0_GUI_RunScriptMessage_RunScriptMessage_constRunScriptMessage.cpp
// FUNCTION: 0x005253D0
GUI::RunScriptMessage::RunScriptMessage(const RunScriptMessage &other) : GUIMessage(other), scriptText(other.scriptText)
{
}
