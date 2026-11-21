#include "../../include/GUI/SetCursorMessage.h"

extern unsigned int DAT_00c31628;

extern ClassInfoNode DAT_00bf0c2c;

// From src/GUI/0x00525440_GUI_SetCursorMessage_SetCursorMessage.cpp
// FUNCTION: 0x00525440
GUI::SetCursorMessage::SetCursorMessage()
{
}

// From src/GUI/0x005254A0_GUI_SetCursorMessage_SetCursorMessage_constSetCursorMessage.cpp
// FUNCTION: 0x005254A0
GUI::SetCursorMessage::SetCursorMessage(const SetCursorMessage& other)
    : Messages::Message(other), text(other.text)
{
}

// From src/GUI/0x005257C0_GUI_SetCursorMessage_CreateDefault.cpp
// FUNCTION: 0x005257C0
void* GUI::SetCursorMessage::CreateDefault()
{
    return new SetCursorMessage();
}

// From src/GUI/0x00525E30_GUI_SetCursorMessage_GetType.cpp
// FUNCTION: 0x00525E30
ClassInfoNode* GUI::SetCursorMessage::GetType()
{
    if ((DAT_00c31628 & 1) == 0) {
        DAT_00c31628 = DAT_00c31628 | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
    return &GUI::SetCursorMessage::s_classInfo;
}

// From src/GUI/0x00525E60_GUI_SetCursorMessage_Clone.cpp
// FUNCTION: 0x00525E60
void* GUI::SetCursorMessage::Clone()
{
    return new SetCursorMessage(*this);
}

// From src/GUI/0x00525ED0_GUI_SetCursorMessage_InitType.cpp
// FUNCTION: 0x00525ED0
void GUI::SetCursorMessage::InitType()
{
    if ((DAT_00c31628 & 1) == 0) {
        DAT_00c31628 = DAT_00c31628 | 1;
        GUI::SetCursorMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
}
