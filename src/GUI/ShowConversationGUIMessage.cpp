// The original translation unit of the object 0x00608830..0x00608A90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/ShowConversationGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowConversationGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowConversationGUIMessage::GetType::s_guard;

#include "GUI/HideConversationGUIMessage.h"

Messages::ClassInfo GUI::HideConversationGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::HideConversationGUIMessage::GetType::s_guard;

// From src/GUI/0x00608830_GUI_ShowConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608830
void *GUI::ShowConversationGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608860_GUI_ShowConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608860
void *GUI::ShowConversationGUIMessage::Clone()
{
    return new ShowConversationGUIMessage(*this);
}

// From src/GUI/0x006088D0_GUI_ShowConversationGUIMessage_InitType.cpp
// FUNCTION: 0x006088D0
void GUI::ShowConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006088F0_GUI_ShowConversationGUIMessage_GetName.cpp
// FUNCTION: 0x006088F0
void *GUI::ShowConversationGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowConversationGUIMessage");
    return &s_name;
}

// From src/GUI/0x00608960_GUI_HideConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608960
void *GUI::HideConversationGUIMessage::GetType()
{
    if ((GUI::HideConversationGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideConversationGUIMessage::GetType::s_guard = GUI::HideConversationGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608990_GUI_HideConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608990
void *GUI::HideConversationGUIMessage::Clone()
{
    return new GUI::HideConversationGUIMessage(*this);
}

// From src/GUI/0x00608A00_GUI_HideConversationGUIMessage_InitType.cpp
// FUNCTION: 0x00608A00
void GUI::HideConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608A20_GUI_HideConversationGUIMessage_GetName.cpp
// FUNCTION: 0x00608A20
void *GUI::HideConversationGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideConversationGUIMessage");
    return &s_name;
}
