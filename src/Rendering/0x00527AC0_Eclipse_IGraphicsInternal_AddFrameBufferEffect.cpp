namespace Renderer {
class Renderer {
public:
    void AddFrameBufferEffect(void* effect);
};
}

namespace Eclipse {
class IGraphics {
public:
    virtual void EnableGameRendering() = 0;
    virtual void StartRenderer() = 0;
    virtual void ChangeDisplayMode() = 0;
    virtual void StopRenderer() = 0;
    virtual void DestroyRegisteredObjects() = 0;
    virtual void ApplyLightQuality() = 0;
    virtual void AddFrameBufferEffect(void* effect) = 0;
    virtual void RemoveFrameBufferEffect(void* effect) = 0;
    virtual void SetCurrentScene(void* scene) = 0;
    virtual void* GetCurrentScene() = 0;
    virtual void SetPlayerPosition() = 0;
    virtual void* CreateSceneCamera(void* name) = 0;
    virtual void vf30() = 0;
    virtual void* CreateScene() = 0;
    virtual void DestroyScene(void* scene) = 0;
    virtual int GetFrequency() = 0;
    virtual void vf40() = 0;
    virtual void SetWindowSize(int width, int height) = 0;
    virtual bool IsFullScreen() = 0;
    virtual void RequestRendererReload() = 0;
    virtual void UpdateFrame() = 0;
    virtual void RenderFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void PresentRect() = 0;
    virtual Renderer::Renderer* vf60() = 0;
    virtual ~IGraphics() {}
};

class IGraphicsInternal : public IGraphics {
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
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition();
    virtual void* CreateSceneCamera(void* name);
    virtual void vf30();
    virtual void* CreateScene();
    virtual void DestroyScene(void* scene);
    virtual int GetFrequency();
    virtual void vf40();
    virtual void SetWindowSize(int width, int height);
    virtual bool IsFullScreen();
    virtual void RequestRendererReload();
    virtual void UpdateFrame();
    virtual void RenderFrame();
    virtual void EndFrame();
    virtual void PresentRect();
    virtual Renderer::Renderer* vf60();
};
}

// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void* effect)
{
    vf60()->AddFrameBufferEffect(effect);
}
