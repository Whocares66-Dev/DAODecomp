#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"
#include "GUI/ScaleformTokenObserver.h"

// FUNCTION: 0x00523BF0
void GUI::GUISystem::OpenScreen(const ECBase::ECString& name)
{
    int sceneId = SceneIdByName(name);
    GUIScene* scene = Scene(sceneId);
    if (scene != 0) {
        if (scaleformManager != 0) {
            const ECBase::ECString& movieName = *scene->filename.GetValueAddress();
            scaleformManager->OpenMovie(sceneId, movieName, scene->layer, scene->movieFlags);
            GuiMovie* movie = scaleformManager->FindMovie(movieName);
            if (movie != 0) {
                movie->unk100 = scene->field_0xBF;
            }
        }
    }
}
