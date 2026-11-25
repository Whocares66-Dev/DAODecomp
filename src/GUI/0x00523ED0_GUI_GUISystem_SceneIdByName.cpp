#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x00523ED0
int GUI::GUISystem::SceneIdByName(const ECBase::ECString& name)
{
    Map<int, GUIScene*>::Iterator i;
    for (scenes.Begin(i); i.valid; scenes.Next(i)) {
        GUIScene* scene = scenes.Value(i);
        if (scene && scene->name == name)
            return scenes.Key(i);
    }
    return -1;
}
