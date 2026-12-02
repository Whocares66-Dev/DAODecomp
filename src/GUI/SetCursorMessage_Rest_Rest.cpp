#include "GUI/SetCursorMessage.h"

Messages::ClassInfo GUI::SetCursorMessage::s_classInfo = {-1, 0};
unsigned int GUI::SetCursorMessage::GetType::s_guard;

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
void *GUI::SetCursorMessage::Create()
{
    return new SetCursorMessage();
}
