#include "GUI/ShowContainerGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowContainerGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowContainerGUIMessage::GetType::s_guard;

// From src/GUI/0x006073C0_GUI_ShowContainerGUIMessage_Create.cpp
// FUNCTION: 0x006073C0
Messages::Message *GUI::ShowContainerGUIMessage::Create()
{
    return new ShowContainerGUIMessage();
}

// From src/GUI/0x00608CF0_GUI_ShowContainerGUIMessage_GetType.cpp
// FUNCTION: 0x00608CF0
__forceinline void *GUI::ShowContainerGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608D20_GUI_ShowContainerGUIMessage_Clone.cpp
// FUNCTION: 0x00608D20
void *GUI::ShowContainerGUIMessage::Clone()
{
    return new ShowContainerGUIMessage(*this);
}

// From src/GUI/0x00608D90_GUI_ShowContainerGUIMessage_InitType.cpp
// FUNCTION: 0x00608D90
void GUI::ShowContainerGUIMessage::InitType()
{
    GUI::ShowContainerGUIMessage::GetType();
}

// From src/GUI/0x00608DB0_GUI_ShowContainerGUIMessage_GetName.cpp
// FUNCTION: 0x00608DB0
void *GUI::ShowContainerGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowContainerGUIMessage");
    return &s_name;
}

// From
// src/GUI/0x0064DC00_GUI_ShowContainerGUIMessage_ForScript_OpenInventory.cpp
// FUNCTION: 0x0064DC00
GUI::ShowContainerGUIMessage::ShowContainerGUIMessage(unsigned int container, unsigned char canAddItems)
    : Messages::Message()
{
    this->container = container;
    this->canAddItems = canAddItems;
}
