#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x00606760
bool GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage(void* message)
{
    CloseScene(3);
    return true;
}
