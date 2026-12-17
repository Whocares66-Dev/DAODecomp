#pragma once

// The engine's graphics interface: the base of Eclipse::IGraphicsInternal (the
// object g_graphics points to). One declaration for the whole program; all 65
// slots and the virtual destructor (slot 65) of the vftable 0x00AF6B4C (66
// slots, all pure but the destructor); IGraphicsInternal 0x00AF6D2C overrides
// them and adds three after the destructor. Names are the address library's
// where it has one (slots 12, 15, 16, 24, 45 and 61 are folded bodies shared
// with other classes).
#include "gfx/GRefCount.h"
#include <vector>

class GFxMovieView;
struct HWND__;
class IExternalDeviceCaps;
class IGameRenderOperation;

namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase

namespace Graphics
{
class IBaseObject;
class ICamera;
class IMoviePlayer;
class ISceneInstance;
class MemoryFootprintTally;
class Texture;
} // namespace Graphics

namespace Math
{
class Vector4f;
}

namespace Multithreading
{
template <class T> class SynchSafePointer;
}

namespace Renderer
{
struct ClearColor;
class FrameBufferEffect;
class Renderer;
class ScaleformRenderer;
class ShaderParameter;
} // namespace Renderer

namespace Eclipse
{
class IGraphics
{
  public:
    virtual void EnableGameRendering() = 0;
    virtual bool StartRenderer(HWND__ *window, unsigned int width, unsigned int height, bool fullscreen, bool useHAL,
                               int) = 0;
    virtual bool ChangeDisplayMode(HWND__ *hwnd, int height, int width, bool fullscreen) = 0;
    virtual bool StopRenderer() = 0;
    virtual bool DestroyRegisteredObjects() = 0;
    virtual void ApplyLightQuality() = 0;
    virtual void AddFrameBufferEffect(Renderer::FrameBufferEffect *effect) = 0;
    virtual void RemoveFrameBufferEffect(Renderer::FrameBufferEffect *effect) = 0;
    virtual void SetCurrentScene(Graphics::ISceneInstance *scene) = 0;
    virtual Graphics::ISceneInstance *GetCurrentScene() = 0;
    virtual void SetPlayerPosition(const Math::Vector4f *position) = 0;
    virtual Graphics::ICamera *CreateSceneCamera(ECBase::ECString *name) = 0;
    virtual void vf30(Graphics::ICamera *object) = 0;
    virtual Graphics::ISceneInstance *CreateScene() = 0;
    virtual void DestroyScene(Graphics::ISceneInstance *scene) = 0;
    virtual int GetWindowHeight() = 0;
    virtual int GetWindowWidth() = 0;
    virtual void SetWindowSize(int width, int height) = 0;
    virtual bool IsFullScreen() = 0;
    virtual void RequestRendererReload() = 0;
    virtual void UpdateFrame(bool stepWorld) = 0;
    virtual void RenderFrame(bool present) = 0;
    virtual void EndFrame(bool present) = 0;
    virtual void PresentRect(int a, int b, int c, int d, HWND__ *e) = 0;
    virtual Renderer::Renderer *GetRenderer() = 0;
    virtual void AdvanceApplicationTime(float dt) = 0;
    virtual void SetSceneTime(double time) = 0;
    virtual void SetApplicationTimePaused(bool paused) = 0;
    virtual void RegisterObject(Graphics::IBaseObject *obj) = 0;
    virtual void UnregisterObject(Graphics::IBaseObject *obj) = 0;
    virtual Graphics::IBaseObject *CreateDebugBox(Math::Vector4f *min, Math::Vector4f *max) = 0;
    virtual Graphics::IBaseObject *CreateDebugMesh(std::vector<float> *points) = 0;
    virtual Graphics::IBaseObject *CreateModelNode(const ECBase::ECString &model, const ECBase::ECString &name,
                                                   int objectId, int actorObjectId, int groupsMask) = 0;
    virtual Graphics::IBaseObject *CreateModelNodeFromNames(ECBase::ECDynArray<ECBase::ECString> *names,
                                                            const ECBase::ECString *objectName, int objectId,
                                                            int actorObjectId, int groupsMask) = 0;
    virtual Graphics::IBaseObject *CreateModelNodeFromFile(ECBase::ECString *name, ECBase::ECString *effectName,
                                                           Graphics::IBaseObject *crustTarget, int objectId,
                                                           int actorObjectId, int groupsMask) = 0;
    virtual void RequestScreenshot(Renderer::ShaderParameter *request, bool deferred, bool hideInterface) = 0;
    virtual void SaveScreenshots() = 0;
    virtual void SetScreenshotSequence(const ECBase::ECString &name) = 0;
    virtual void SetWorldVisible(bool visible) = 0;
    virtual void SetShadowsEnabled(bool enabled) = 0;
    virtual void SetAnimationEnabled(bool enabled) = 0;
    virtual void SetSimplePixelShaders(bool value) = 0;
    virtual void SetFrameEffectsEnabled(bool enabled) = 0;
    virtual void SetFlag_0xC6(bool value) = 0;
    virtual void SetCharacterLightRig(bool value) = 0;
    virtual void SetIgnoreVoicePosition(unsigned char flag) = 0;
    virtual ECBase::ECString &SetDefaultSubmissionQueue(const ECBase::ECString &value) = 0;
    virtual IExternalDeviceCaps *GetDisplayEnumerator() = 0;
    virtual Graphics::IMoviePlayer *GetMoviePlayer() = 0;
    virtual void ForwardToRenderers(Graphics::MemoryFootprintTally *x) = 0;
    virtual Renderer::ScaleformRenderer *GetScaleformRenderer() = 0;
    virtual void AddGuiMovie(GPtr<GFxMovieView> view, int layer,
                             const Multithreading::SynchSafePointer<Graphics::Texture> &renderTarget) = 0;
    virtual void RemoveGuiMovie(GPtr<GFxMovieView> movie) = 0;
    virtual void MarkMixGuiMoviesDirty() = 0;
    virtual bool IsDeviceReady() = 0;
    virtual void SetDeviceReady(bool value) = 0;
    virtual void ResetDevice() = 0;
    virtual void SetClearColor(const Renderer::ClearColor *rgba) = 0;
    virtual void AddEndFrameTask(IGameRenderOperation *task) = 0;
    virtual void RemoveEndFrameTask(IGameRenderOperation *task) = 0;
    virtual void SetLoadingScreenRendering(bool on) = 0;
    virtual bool IsLoadingScreenOn() = 0;
    virtual bool IsGameRenderingEnabled() = 0;
    virtual void BeginPillarbox() = 0;
    virtual void EndPillarbox() = 0;
    virtual ~IGraphics()
    {
    }
};
} // namespace Eclipse
