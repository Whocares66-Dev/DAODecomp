#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x0060B2E0
bool GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage(const ::HideFullScreenGUIMessage& message)
{
    FinishFullScreenGUIForMode();
    PopAllFullScreens();
    return true;
}
