#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00524140
void GUI::GUISystem::CacheScene(unsigned int id)
{
    if (id != 0xffffffff) {
        unsigned int key = id;
        if (cachedSceneIds.IndexOf(id) == -1) {
            cachedSceneIds.push_back(id);
        }
        GUIScene* scene = Scene(key);
        if (scene != 0) {
            ScaleformManager* m = scaleformManager;
            if (m != 0) {
                m->PreloadMovieDef(*scene->filename.GetValueAddress());
            }
        }
    }
}
