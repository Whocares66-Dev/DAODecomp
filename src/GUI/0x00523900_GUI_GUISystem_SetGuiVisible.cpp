#include "GUI/GUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00523900
void GUI::GUISystem::SetGuiVisible(bool visible)
{
    guiVisible = visible;
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        m->SetRunning(visible);
        return;
    }
}
