#include "GUI/DragonAgeGUISystem.h"

// FUNCTION: 0x0060FAC0
void GUI::DragonAgeGUISystem::HideAndUnstack(unsigned int sceneId)
{
    CloseScene(sceneId);
    fullScreens.RemoveValue(sceneId);
}
