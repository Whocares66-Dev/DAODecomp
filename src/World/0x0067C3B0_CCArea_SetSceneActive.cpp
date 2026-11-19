namespace Graphics { class ISceneInstance; }

class EclipseGame {
public:
    static EclipseGame* __stdcall Get(Graphics::ISceneInstance* scene);
    void SetCurrentScene();
};

class CCArea {
public:
    int pad0[0x45C / 4];
    bool sceneActive;
    int pad1[(0x62C - 0x460) / 4];
    Graphics::ISceneInstance* scene;
    void SetCurrentFrameEffects(bool active);
    void SetSceneActive(bool active);
};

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
