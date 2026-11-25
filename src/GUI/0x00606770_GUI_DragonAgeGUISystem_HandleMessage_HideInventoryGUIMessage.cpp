#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606770
bool GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage(const ::GUI::HideInventoryGUIMessage& message)
{
    CloseScene(8);
    return true;
}
