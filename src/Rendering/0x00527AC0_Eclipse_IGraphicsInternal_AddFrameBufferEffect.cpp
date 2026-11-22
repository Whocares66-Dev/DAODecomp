#include "Eclipse/IGraphics.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class Renderer {
public:
    void AddFrameBufferEffect(void* effect);
};
}

namespace Eclipse {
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
    virtual void vf60();
};
}

// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void* effect)
{
    // Slot 0x60 returns the renderer here; the shared interface leaves its return unspecified.
    typedef Renderer::Renderer* (__thiscall *GetRenderer)(IGraphics*);
    reinterpret_cast<GetRenderer>((*reinterpret_cast<void***>(this))[0x60 / sizeof(void*)])(this)->AddFrameBufferEffect(effect);
}
