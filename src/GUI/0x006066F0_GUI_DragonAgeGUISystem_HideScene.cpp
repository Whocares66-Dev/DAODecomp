#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x006066F0
bool GUI::DragonAgeGUISystem::HideScene(int sceneId)
{
    if (sceneId != -1) {
        GUIScene* scene = Scene(sceneId);
        if (scene != 0) {
            scene->Hide();
            return true;
        }
    }
    return false;
}
