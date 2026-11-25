#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005241A0
void GUI::GUISystem::UncacheAllScenes()
{
    for (unsigned i = 0; i < cachedSceneIds.size(); ++i) {
        GUIScene* scene = Scene(cachedSceneIds[i]);
        if (scene != 0) {
            ScaleformManager* sm = scaleformManager;
            if (sm != 0) {
                const ECBase::ECString& name = *scene->filename.GetValueAddress();
                if (!sm->HasMovie(name))
                    scaleformManager->RemoveMovie(name, true);
            }
        }
    }
    cachedSceneIds.Clear(false);
}
