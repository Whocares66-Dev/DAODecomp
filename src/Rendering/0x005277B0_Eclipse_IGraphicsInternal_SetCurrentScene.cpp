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

    char pad0[0x54];
    void* currentScene;
};
}

// FUNCTION: 0x005277B0
void Eclipse::IGraphicsInternal::SetCurrentScene(void* scene)
{
    currentScene = scene;
    ApplyLightQuality();
}
