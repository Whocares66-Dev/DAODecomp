#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICrafting.h"
#include "ShowCraftingGUIMessage.h"
#include "SetFullScreenGUIMessage.h"

// FUNCTION: 0x0060B300
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage(const ::ShowCraftingGUIMessage& message)
{
    GUICrafting* crafting = static_cast<GUICrafting*>(Scene(0x26));
    if (crafting != 0) {
        unsigned int value = message.unk4;
        crafting->GUICrafting_data.Set(value);
        if (!crafting->shown) {
            HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(L"Crafting"));
        }
    }
    return true;
}
