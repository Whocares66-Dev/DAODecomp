namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

class EclipseGame {
public:
    void SetCurrentScene(void* scene);
    char pad0[0x4c];
    void* mainScene;
};

// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(void* scene)
{
    if (scene == 0) {
        g_graphics->SetCurrentScene(mainScene);
        return;
    }
    g_graphics->SetCurrentScene(scene);
}
