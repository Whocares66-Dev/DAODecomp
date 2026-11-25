#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606720
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage(void* message)
{
    if (mainInterfaceOn)
        HideHud();
    else
        ShowHud();
    mainInterfaceOn = !mainInterfaceOn;
    return true;
}
