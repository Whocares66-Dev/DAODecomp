// The original translation unit of the object 0x006072E0..0x006073C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ShowCraftingGUIMessage.h"
#include "ECBase/ECString.h"

#include "HideCraftingGUIMessage.h"

// From src/Messaging/0x006072E0_ShowCraftingGUIMessage_Create.cpp
// FUNCTION: 0x006072E0
void *ShowCraftingGUIMessage::Create()
{
    ShowCraftingGUIMessage *p = new ShowCraftingGUIMessage();
    return p;
}

// From src/Messaging/0x00607360_HideCraftingGUIMessage_Create.cpp
// FUNCTION: 0x00607360
void *HideCraftingGUIMessage::Create()
{
    return new HideCraftingGUIMessage();
}
