#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x00606750
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayContextMenuMessage(const ::DisplayContextMenuMessage& message)
{
    ShowScene(3);
    return true;
}
