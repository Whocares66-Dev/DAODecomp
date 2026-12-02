#include "GUI/GoToForumsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToForumsMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToForumsMessage::GetType::s_guard;

// From src/GUI/0x00607840_GUI_GoToForumsMessage_CreateDefault.cpp
// FUNCTION: 0x00607840
void *GUI::GoToForumsMessage::Create()
{
    return new GoToForumsMessage();
}

// From src/GUI/0x00609980_GUI_GoToForumsMessage_GetType.cpp
// FUNCTION: 0x00609980
void *GUI::GoToForumsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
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
