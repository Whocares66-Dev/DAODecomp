#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

#include "EclipseGame.h"


// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(void* scene)
{
    if (scene == 0) {
        g_graphics->SetCurrentScene((Graphics::ISceneInstance*)mainScene);
        return;
    }
    g_graphics->SetCurrentScene((Graphics::ISceneInstance*)scene);
}
