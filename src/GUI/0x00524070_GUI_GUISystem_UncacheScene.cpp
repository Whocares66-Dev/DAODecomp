#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00524070
void GUI::GUISystem::UncacheScene(unsigned int id)
{
    unsigned int key = id;
    if (key != 0xffffffff) {
        cachedSceneIds.RemoveValue(id);
        GUIScene* scene = Scene(key);
        if (scene != 0) {
            ScaleformManager* m = scaleformManager;
            if (m != 0) {
                const ECBase::ECString& name = *scene->filename.GetValueAddress();
                if (!m->HasMovie(name)) {
                    scaleformManager->RemoveMovie(name, true);
                }
            }
        }
    }
}
