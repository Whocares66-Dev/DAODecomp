#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x006067B0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage(void* message)
{
    CloseScene(1);
    return true;
}
