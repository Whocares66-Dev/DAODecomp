#include "GUI/GoToItemMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::GoToItemMessage::s_classInfo = {-1, 0};
unsigned int GUI::GoToItemMessage::GetType::s_guard;

// From src/GUI/0x00607670_GUI_GoToItemMessage_CreateDefault.cpp
// FUNCTION: 0x00607670
void *GUI::GoToItemMessage::Create()
{
    return new GoToItemMessage();
}

// From src/GUI/0x00609490_GUI_GoToItemMessage_GetType.cpp
// FUNCTION: 0x00609490
void *GUI::GoToItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006094C0_GUI_GoToItemMessage_Clone.cpp
// FUNCTION: 0x006094C0
void *GUI::GoToItemMessage::Clone()
{
    GoToItemMessage *result = 0;
    result = new GoToItemMessage(*this);
    return result;
}

// From src/GUI/0x00609530_GUI_GoToItemMessage_InitType.cpp
// FUNCTION: 0x00609530
void GUI::GoToItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609550_GUI_GoToItemMessage_GetName.cpp
// FUNCTION: 0x00609550
void *GUI::GoToItemMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToItemMessage");
    return &s_name;
}
