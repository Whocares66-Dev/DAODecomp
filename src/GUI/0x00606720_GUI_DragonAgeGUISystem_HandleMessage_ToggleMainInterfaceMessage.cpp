#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606720
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage(const ::ToggleMainInterfaceMessage& message)
{
    if (mainInterfaceOn)
        HideHud();
    else
        ShowHud();
    mainInterfaceOn = !mainInterfaceOn;
    return true;
}
