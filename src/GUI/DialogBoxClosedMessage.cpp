#include "PCH/GUIPCH.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::DialogBoxClosedMessage::s_classInfo = {-1, 0};
unsigned int GUI::DialogBoxClosedMessage::GetType::s_guard;

// From src/GUI/0x004B24A0_GUI_DialogBoxClosedMessage_GetType.cpp
// FUNCTION: 0x004B24A0
void *GUI::DialogBoxClosedMessage::GetType()
{
    if ((GUI::DialogBoxClosedMessage::GetType::s_guard & 1) == 0)
    {
        GUI::DialogBoxClosedMessage::GetType::s_guard = GUI::DialogBoxClosedMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x004B24D0_GUI_DialogBoxClosedMessage_InitType.cpp
// FUNCTION: 0x004B24D0
void GUI::DialogBoxClosedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
