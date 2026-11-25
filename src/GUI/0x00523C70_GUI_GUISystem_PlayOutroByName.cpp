#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00523C70
void GUI::GUISystem::PlayOutroByName(const ECBase::ECString& name)
{
    GUIScene* scene = Scene(SceneIdByName(name));
    if (scene != 0) {
        ScaleformManager* m = scaleformManager;
        if (m != 0) {
            m->PlayOutro(*scene->filename.GetValueAddress());
        }
    }
}
