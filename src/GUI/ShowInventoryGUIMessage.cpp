#include "GUI/ShowInventoryGUIMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo GUI::ShowInventoryGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowInventoryGUIMessage::GetType::s_guard;

// From src/GUI/0x00606FA0_GUI_ShowInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00606FA0
void *GUI::ShowInventoryGUIMessage::Create()
{
    GUI::ShowInventoryGUIMessage *p = new GUI::ShowInventoryGUIMessage();
    return p;
}

// From src/GUI/0x00608320_GUI_ShowInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x00608320
void *GUI::ShowInventoryGUIMessage::GetType()
{
    if ((GUI::ShowInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowInventoryGUIMessage::GetType::s_guard = GUI::ShowInventoryGUIMessage::GetType::s_guard | 1;
        GUI::ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowInventoryGUIMessage::s_classInfo;
}

// From src/GUI/0x00608350_GUI_ShowInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x00608350
void *GUI::ShowInventoryGUIMessage::Clone()
{
    return new GUI::ShowInventoryGUIMessage(*this);
}

// From src/GUI/0x006083D0_GUI_ShowInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x006083D0
void GUI::ShowInventoryGUIMessage::InitType()
{
    if ((GUI::ShowInventoryGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowInventoryGUIMessage::GetType::s_guard = GUI::ShowInventoryGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006083F0_GUI_ShowInventoryGUIMessage_Read.cpp
// FUNCTION: 0x006083F0
void GUI::ShowInventoryGUIMessage::Read(void *ar)
{
    static_cast<Messages::DataStream *>(ar)->ReadBool(&this->showContainer);
    static_cast<Messages::DataStream *>(ar)->ReadUInt32(&this->containerId);
    static_cast<Messages::DataStream *>(ar)->ReadBool(&this->canAddItemsToContainer);
}

// From src/GUI/0x00608430_GUI_ShowInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608430
void *GUI::ShowInventoryGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowInventoryGUIMessage");
    return &s_name;
}
