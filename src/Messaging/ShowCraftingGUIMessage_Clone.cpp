// The original translation unit of the object 0x0060A840..0x0060A920 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowCraftingGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowCraftingGUIMessage::s_classInfo = {-1, 0};

unsigned int ShowCraftingGUIMessage::GetType::s_guard;

// From src/Messaging/0x0060A840_ShowCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A840
void *ShowCraftingGUIMessage::Clone()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage(*this);
    return p;
}

// From src/Messaging/0x0060A8B0_ShowCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A8B0
void *ShowCraftingGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCraftingGUIMessage");
    return &s_name;
}
