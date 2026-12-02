#include "GUI/ShowDialogBoxMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowDialogBoxMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowDialogBoxMessage::GetType::s_guard;

// From src/GUI/0x00607960_GUI_ShowDialogBoxMessage_CreateDefault.cpp
// FUNCTION: 0x00607960
void *GUI::ShowDialogBoxMessage::Create()
{
    return new ShowDialogBoxMessage;
}

// From src/GUI/0x00609D10_GUI_ShowDialogBoxMessage_GetType.cpp
// FUNCTION: 0x00609D10
void *GUI::ShowDialogBoxMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609D40_GUI_ShowDialogBoxMessage_Clone.cpp
// FUNCTION: 0x00609D40
void *GUI::ShowDialogBoxMessage::Clone()
{
    return new ShowDialogBoxMessage(*this);
}

// From src/GUI/0x00609DB0_GUI_ShowDialogBoxMessage_InitType.cpp
// FUNCTION: 0x00609DB0
void GUI::ShowDialogBoxMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609DD0_GUI_ShowDialogBoxMessage_GetName.cpp
// FUNCTION: 0x00609DD0
void *GUI::ShowDialogBoxMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowDialogBoxMessage");
    return &s_name;
}
