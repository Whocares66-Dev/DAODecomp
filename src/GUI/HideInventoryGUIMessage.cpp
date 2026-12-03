#include "GUI/HideInventoryGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::HideInventoryGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::HideInventoryGUIMessage::GetType::s_guard;

// From src/GUI/0x00607020_GUI_HideInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00607020
Messages::Message *GUI::HideInventoryGUIMessage::Create()
{
    return new HideInventoryGUIMessage();
}

// From src/GUI/0x006084A0_GUI_HideInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x006084A0
void *GUI::HideInventoryGUIMessage::GetType()
{
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideInventoryGUIMessage::GetType::s_guard = GUI::HideInventoryGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006084D0_GUI_HideInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x006084D0
void *GUI::HideInventoryGUIMessage::Clone()
{
    return new HideInventoryGUIMessage(*this);
}

// From src/GUI/0x00608540_GUI_HideInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x00608540
void GUI::HideInventoryGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608560_GUI_HideInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608560
void *GUI::HideInventoryGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideInventoryGUIMessage");
    return &s_name;
}
