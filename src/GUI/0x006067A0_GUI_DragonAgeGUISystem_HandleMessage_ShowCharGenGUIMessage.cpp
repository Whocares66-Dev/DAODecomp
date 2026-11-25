#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x006067A0
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage(const ::GUI::ShowCharGenGUIMessage& message)
{
    ShowScene(1);
    return true;
}
