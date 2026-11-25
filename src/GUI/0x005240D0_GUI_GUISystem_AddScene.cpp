#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x005240D0
void GUI::GUISystem::AddScene(int id, GUIScene* scene)
{
    if (scenes.entries.find(id) == scenes.entries.end()) {
        scenes.entries.insert(std::pair<const int, GUIScene*>(id, scene));
        scene->system = this;
        scene->RegisterClass();
    }
}
