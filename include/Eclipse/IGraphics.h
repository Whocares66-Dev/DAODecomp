#pragma once
// The engine's graphics interface: the base of Eclipse::IGraphicsInternal (the object g_graphics points to). One
// declaration for the whole program; slots 0..33 of the vftable at 0x00AF6D2C (the interface's part of it; IGraphicsInternal adds the rest and a virtual destructor at slot 65). Names are the address
// library's where it has one (slots 12, 15, 16, 24, 45 and 61 are folded bodies shared with other classes).
namespace ECBase { class ECString; }

class IGameRenderOperation;
class GFxMovieView;
namespace Graphics { class ISceneInstance; class IBaseObject; }
namespace Math { class Vector4f; }
namespace Renderer { class Renderer; class ScaleformRenderer; }
namespace Eclipse {
class IGraphics {
public:
    virtual void EnableGameRendering() = 0;
    virtual bool StartRenderer(unsigned int a, unsigned int b, unsigned int c, bool d, bool e, int f) = 0;
    virtual bool ChangeDisplayMode(void* hwnd, int height, int width, bool fullscreen) = 0;
    virtual bool StopRenderer() = 0;
    virtual bool DestroyRegisteredObjects() = 0;
    virtual void ApplyLightQuality() = 0;
    virtual void AddFrameBufferEffect(void* effect) = 0;
    virtual void RemoveFrameBufferEffect(void* effect) = 0;
    virtual void SetCurrentScene(Graphics::ISceneInstance* scene) = 0;
    virtual Graphics::ISceneInstance* GetCurrentScene() = 0;
    virtual void SetPlayerPosition(const Math::Vector4f* position) = 0;
    virtual void* CreateSceneCamera(void* name) = 0;
    virtual void vf30() = 0;
    virtual Graphics::ISceneInstance* CreateScene() = 0;
    virtual void DestroyScene(Graphics::ISceneInstance* scene) = 0;
    virtual int GetFrequency() = 0;
    virtual int vf40() = 0;
    virtual void SetWindowSize(int width, int height) = 0;
    virtual bool IsFullScreen() = 0;
    virtual void RequestRendererReload() = 0;
    virtual void UpdateFrame(bool stepWorld) = 0;
    virtual void RenderFrame(bool present) = 0;
    virtual void EndFrame(bool present) = 0;
    virtual void PresentRect(void* a, void* b, void* c, void* d, void* e) = 0;
    virtual Renderer::Renderer* GetRenderer() = 0;
    virtual void AdvanceApplicationTime(float dt) = 0;
    virtual void SetSceneTime(double time) = 0;
    virtual void SetApplicationTimePaused(bool paused) = 0;
    virtual void RegisterObject(Graphics::IBaseObject* obj) = 0;
    virtual void UnregisterObject(Graphics::IBaseObject* obj) = 0;
    virtual void* CreateDebugBox(void* min, void* max) = 0;
    virtual void* CreateDebugMesh(void* points) = 0;
    virtual Graphics::IBaseObject* CreateModelNode(const ECBase::ECString& model, const ECBase::ECString& name, int a3, int a4, int a5) = 0;
    virtual void* CreateModelNodeFromNames(void* names, void* a2, void* a3, void* a4, void* a5) = 0;
    ~IGraphics();
};
}
