namespace Graphics { class ISceneInstance; }

class EclipseGame {
public:
    static EclipseGame* __stdcall Get(Graphics::ISceneInstance* scene);
    void SetCurrentScene();
};

#include "CCArea.h"


// FUNCTION: 0x0067C3B0
void CCArea::SetSceneActive(bool active)
{
    EclipseGame* game;
    if (active) {
        game = EclipseGame::Get(scene);
    } else {
        game = EclipseGame::Get(0);
    }
    game->SetCurrentScene();
    SetCurrentFrameEffects(active);
    sceneActive = active;
}
