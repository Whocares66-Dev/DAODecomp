#include "GUI/RunClientScriptMessage.h"

Messages::ClassInfo GUI::RunClientScriptMessage::s_classInfo = {-1, 0};
unsigned int GUI::RunClientScriptMessage::GetType::s_guard;

// From src/GUI/0x005256E0_GUI_RunClientScriptMessage_CreateDefault.cpp
// FUNCTION: 0x005256E0
void *GUI::RunClientScriptMessage::Create()
{
    return new RunClientScriptMessage();
}

// From src/GUI/0x00525C10_GUI_RunClientScriptMessage_GetType.cpp
// FUNCTION: 0x00525C10
void *GUI::RunClientScriptMessage::GetType()
{
    if ((GUI::RunClientScriptMessage::GetType::s_guard & 1) == 0)
    {
        GUI::RunClientScriptMessage::GetType::s_guard = GUI::RunClientScriptMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00525C50_GUI_RunClientScriptMessage_Clone.cpp
// FUNCTION: 0x00525C50
void *GUI::RunClientScriptMessage::Clone()
{
    return new RunClientScriptMessage(*this);
}

// From src/GUI/0x00525CC0_GUI_RunClientScriptMessage_InitType.cpp
// FUNCTION: 0x00525CC0
void GUI::RunClientScriptMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}
