// The original translation unit of the object 0x0064DC00..0x0064DC30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ShowContainerGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowContainerGUIMessage::s_classInfo = {-1, 0};

unsigned int GUI::ShowContainerGUIMessage::GetType::s_guard;

// From
// src/GUI/0x0064DC00_GUI_ShowContainerGUIMessage_ForScript_OpenInventory.cpp
// FUNCTION: 0x0064DC00
GUI::ShowContainerGUIMessage::ShowContainerGUIMessage(unsigned int container, unsigned char canAddItems)
    : Messages::Message()
{
    this->container = container;
    this->canAddItems = canAddItems;
}
