#include "PCH/GUIPCH.h"
#include "GUI/GoToForumsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToForumsMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToForumsMessage::GetType::s_guard;

// From src/GUI/0x00609980_GUI_GoToForumsMessage_GetType.cpp
// FUNCTION: 0x00609980
void *GUI::GoToForumsMessage::GetType()
{
    if ((GUI::GoToForumsMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GoToForumsMessage::GetType::s_guard = GUI::GoToForumsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006099B0_GUI_GoToForumsMessage_Clone.cpp
// FUNCTION: 0x006099B0
void *GUI::GoToForumsMessage::Clone()
{
    GoToForumsMessage *p = new GoToForumsMessage(*this);
    return p;
}

// From src/GUI/0x00609A20_GUI_GoToForumsMessage_InitType.cpp
// FUNCTION: 0x00609A20
void GUI::GoToForumsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609A40_GUI_GoToForumsMessage_GetName.cpp
// FUNCTION: 0x00609A40
void *GUI::GoToForumsMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToForumsMessage");
    return &s_name;
}
