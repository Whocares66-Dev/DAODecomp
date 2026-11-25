#include "CCArea.h"
#include "EclipseGame.h"

// FUNCTION: 0x0067C3B0
void CCArea::SetSceneActive(bool active)
{
    if (active) {
        EclipseGame::Get()->SetCurrentScene(scene);
    } else {
        EclipseGame::Get()->SetCurrentScene(0);
    }
    SetCurrentFrameEffects(active);
    sceneActive = active;
}
