#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00523CB0
void GUI::GUISystem::HideScreen(const ECBase::ECString& name)
{
    GUIScene* scene = Scene(SceneIdByName(name));
    if (scene != 0) {
        ScaleformManager* m = scaleformManager;
        if (m != 0) {
            m->HideMovie(*scene->filename.GetValueAddress());
        }
    }
}
