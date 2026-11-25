#include "GUI/DragonAgeGUISystem.h"


// FUNCTION: 0x006067B0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage(const ::GUI::HideCharGenGUIMessage& message)
{
    CloseScene(1);
    return true;
}
