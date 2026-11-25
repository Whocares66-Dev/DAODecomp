#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00523FF0
void GUI::GUISystem::CloseScreen(const ECBase::ECString& name)
{
    unsigned int sceneId = SceneIdByName(name);
    GUIScene* scene = Scene(sceneId);
    if (scene != 0) {
        ScaleformManager* m = scaleformManager;
        if (m == 0) return;
        const ECBase::ECString& movie = *scene->filename.GetValueAddress();
        m->StopMovie(movie);
        bool alsoUnload = true;
        if (cachedSceneIds.VectorContains(sceneId)) {
            alsoUnload = false;
        }
        scaleformManager->RemoveMovie(movie, alsoUnload);
    }
}
