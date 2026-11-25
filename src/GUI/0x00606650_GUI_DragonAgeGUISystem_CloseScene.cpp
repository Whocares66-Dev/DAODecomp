#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x00606650
bool GUI::DragonAgeGUISystem::CloseScene(int sceneId)
{
    if (sceneId != -1) {
        GUIScene* scene = Scene(sceneId);
        if (scene != 0) {
            if (scene->shown || scene->hiddenKept) {
                scene->Close();
            }
            return true;
        }
    }
    return false;
}
