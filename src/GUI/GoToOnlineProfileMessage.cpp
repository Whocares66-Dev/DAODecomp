#include "GUI/GoToOnlineProfileMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToOnlineProfileMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToOnlineProfileMessage::GetType::s_guard;

// From src/GUI/0x006078A0_GUI_GoToOnlineProfileMessage_CreateDefault.cpp
// FUNCTION: 0x006078A0
GUI::GoToOnlineProfileMessage *GUI::GoToOnlineProfileMessage::Create()
{
    return new GoToOnlineProfileMessage();
}

// From src/GUI/0x00609AB0_GUI_GoToOnlineProfileMessage_GetType.cpp
// FUNCTION: 0x00609AB0
void *GUI::GoToOnlineProfileMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609AE0_GUI_GoToOnlineProfileMessage_Clone.cpp
// FUNCTION: 0x00609AE0
void *GUI::GoToOnlineProfileMessage::Clone()
{
    return new GoToOnlineProfileMessage(*this);
}

// From src/GUI/0x00609B50_GUI_GoToOnlineProfileMessage_InitType.cpp
// FUNCTION: 0x00609B50
void GUI::GoToOnlineProfileMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609B70_GUI_GoToOnlineProfileMessage_GetName.cpp
// FUNCTION: 0x00609B70
void *GUI::GoToOnlineProfileMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToOnlineProfileMessage");
    return &s_name;
}
