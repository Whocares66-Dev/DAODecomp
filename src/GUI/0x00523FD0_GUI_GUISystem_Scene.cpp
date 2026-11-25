#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"

// FUNCTION: 0x00523FD0
GUI::GUIScene* GUI::GUISystem::Scene(int key)
{
    return scenes.FindValue(key);
}
