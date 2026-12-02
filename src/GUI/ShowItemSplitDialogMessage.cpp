#include "GUI/ShowItemSplitDialogMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowItemSplitDialogMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowItemSplitDialogMessage::GetType::s_guard;

// From src/GUI/0x006079C0_GUI_ShowItemSplitDialogMessage_CreateDefault.cpp
// FUNCTION: 0x006079C0
void *GUI::ShowItemSplitDialogMessage::Create()
{
    return new GUI::ShowItemSplitDialogMessage();
}

// From src/GUI/0x00609E40_GUI_ShowItemSplitDialogMessage_GetType.cpp
// FUNCTION: 0x00609E40
void *GUI::ShowItemSplitDialogMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609E70_GUI_ShowItemSplitDialogMessage_Clone.cpp
// FUNCTION: 0x00609E70
void *GUI::ShowItemSplitDialogMessage::Clone()
{
    return new GUI::ShowItemSplitDialogMessage(*this);
}

// From src/GUI/0x00609EE0_GUI_ShowItemSplitDialogMessage_InitType.cpp
// FUNCTION: 0x00609EE0
void GUI::ShowItemSplitDialogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609F00_GUI_ShowItemSplitDialogMessage_GetName.cpp
// FUNCTION: 0x00609F00
void *GUI::ShowItemSplitDialogMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowItemSplitDialogMessage");
    return &s_name;
}
