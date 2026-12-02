#include "GUI/RunScriptMessage.h"

Messages::ClassInfo GUI::RunScriptMessage::s_classInfo = {-1, 0};
unsigned int GUI::RunScriptMessage::GetType::s_guard;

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

// From src/GUI/0x00525750_GUI_RunScriptMessage_CreateDefault.cpp
// FUNCTION: 0x00525750
void *GUI::RunScriptMessage::Create()
{
    return new RunScriptMessage();
}

// From src/GUI/0x00525D20_GUI_RunScriptMessage_GetType.cpp
// FUNCTION: 0x00525D20
void *GUI::RunScriptMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525D60_GUI_RunScriptMessage_Clone.cpp
// FUNCTION: 0x00525D60
void *GUI::RunScriptMessage::Clone()
{
    return new RunScriptMessage(*this);
}

// From src/GUI/0x00525DD0_GUI_RunScriptMessage_InitType.cpp
// FUNCTION: 0x00525DD0
void GUI::RunScriptMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}
