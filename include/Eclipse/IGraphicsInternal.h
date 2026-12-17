#pragma once
// Eclipse::IGraphicsInternal: the engine's graphics object (g_graphics; vftable
// 0x00AF6D2C, RTTI base Eclipse::IGraphics, size 0x188, built by CreateGraphics
// 0x0052BD90 through the constructor 0x0052AC20). One declaration for the whole
// program. Field names and offsets: the constructor, the address library's
// struct rows and the member functions' own accesses.
#include "Eclipse/IGraphics.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/Event.h"
#include "DefaultSet.h"
#include "GuiMovieEntry.h"
#include <vector>
#include "ECFileAccess/ImageTextInfoFwd.h"

namespace Graphics
{
class Texture;
}
namespace Graphics
{
class IMoviePlayer;
}
namespace Renderer
{
class ShaderParameter;
}
namespace Renderer
{
struct ClearColor;
}
namespace Math
{
struct Float4;
}
namespace Graphics
{
class MemoryFootprintTally;
}
class IExternalDeviceCaps;
namespace Graphics
{
class ICamera;
}
namespace Renderer
{
class SubmissionQueueNULL;
}
namespace Renderer
{
class ThreadedGraphicsDriver;
}
struct HWND__;

namespace Graphics
{
class GraphicsDriver;
class MaterialObjectInstance;
class Batch;
} // namespace Graphics
namespace GraphicsStructures
{
class Object;
}
namespace Renderer
{
class RenderCommandProcessorTask;
}
namespace Eclipse
{
class UpdateAndRenderLoadingGUITask;

class IGraphicsInternal : public IGraphics
{
  public:
    IGraphicsInternal();
    virtual void EnableGameRendering();
    virtual bool StartRenderer(HWND__ *window, unsigned int width, unsigned int height, bool fullscreen, bool useHAL,
                               int);
    virtual bool ChangeDisplayMode(HWND__ *hwnd, int height, int width, bool fullscreen);
    virtual bool StopRenderer();
    virtual bool DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(Renderer::FrameBufferEffect *effect);
    virtual void RemoveFrameBufferEffect(Renderer::FrameBufferEffect *effect);
    virtual void SetCurrentScene(Graphics::ISceneInstance *scene);
    virtual Graphics::ISceneInstance *GetCurrentScene();
    virtual void SetPlayerPosition(const Math::Vector4f *position);
    virtual Graphics::ICamera *CreateSceneCamera(ECBase::ECString *name);
    virtual void vf30(Graphics::ICamera *object);
    virtual Graphics::ISceneInstance *CreateScene();
    virtual void DestroyScene(Graphics::ISceneInstance *scene);
    virtual int GetWindowHeight();
    virtual int GetWindowWidth();
    virtual void SetWindowSize(int width, int height);
    virtual bool IsFullScreen();
    virtual void RequestRendererReload();
    virtual void UpdateFrame(bool stepWorld);
    virtual void RenderFrame(bool present);
    virtual void EndFrame(bool present);
    virtual void PresentRect(int a, int b, int c, int d, HWND__ *e);
    virtual Renderer::Renderer *GetRenderer();
    virtual void AdvanceApplicationTime(float dt);
    virtual void SetSceneTime(double time);
    virtual void SetApplicationTimePaused(bool paused);
    virtual void RegisterObject(Graphics::IBaseObject *obj);
    virtual void UnregisterObject(Graphics::IBaseObject *obj);
    virtual Graphics::IBaseObject *CreateDebugBox(Math::Vector4f *min, Math::Vector4f *max);
    virtual Graphics::IBaseObject *CreateDebugMesh(std::vector<float> *points);
    virtual Graphics::IBaseObject *CreateModelNode(const ECBase::ECString &model, const ECBase::ECString &name,
                                                   int objectId, int actorObjectId, int groupsMask);
    virtual Graphics::IBaseObject *CreateModelNodeFromNames(ECBase::ECDynArray<ECBase::ECString> *names,
                                                            const ECBase::ECString *objectName, int objectId,
                                                            int actorObjectId, int groupsMask);
    virtual Graphics::IBaseObject *CreateModelNodeFromFile(ECBase::ECString *name, ECBase::ECString *effectName,
                                                           Graphics::IBaseObject *crustTarget, int objectId,
                                                           int actorObjectId, int groupsMask);
    virtual void RequestScreenshot(Renderer::ShaderParameter *request, bool deferred, bool hideInterface);
    virtual void SaveScreenshots();
    virtual void SetScreenshotSequence(const ECBase::ECString &name);
    virtual void SetWorldVisible(bool visible);
    virtual void SetShadowsEnabled(bool enabled);
    virtual void SetAnimationEnabled(bool enabled);
    virtual void SetSimplePixelShaders(bool value);
    virtual void SetFrameEffectsEnabled(bool enabled);
    virtual void SetFlag_0xC6(bool value);
    virtual void SetCharacterLightRig(bool value);
    virtual void SetIgnoreVoicePosition(unsigned char flag);
    virtual ECBase::ECString &SetDefaultSubmissionQueue(const ECBase::ECString &value);
    virtual IExternalDeviceCaps *GetDisplayEnumerator();
    virtual Graphics::IMoviePlayer *GetMoviePlayer();
    virtual void ForwardToRenderers(Graphics::MemoryFootprintTally *x);
    virtual Renderer::ScaleformRenderer *GetScaleformRenderer();
    virtual void AddGuiMovie(GPtr<GFxMovieView> view, int layer,
                             const Multithreading::SynchSafePointer<Graphics::Texture> &renderTarget); // 0x0052B490
    virtual void RemoveGuiMovie(GPtr<GFxMovieView> movie);                                             // 0x00529B10
    virtual void MarkMixGuiMoviesDirty();                                                              // 0x0052BBA0
    virtual bool IsDeviceReady();
    virtual void SetDeviceReady(bool value);
    virtual void ResetDevice();
    virtual void SetClearColor(const Renderer::ClearColor *rgba);
    virtual void AddEndFrameTask(IGameRenderOperation *task);
    virtual void RemoveEndFrameTask(IGameRenderOperation *task);
    virtual void SetLoadingScreenRendering(bool on);
    virtual bool IsLoadingScreenOn();
    virtual bool IsGameRenderingEnabled();
    virtual void BeginPillarbox();
    virtual void EndPillarbox();
    virtual ~IGraphicsInternal();
    virtual void SetCutsceneRunning();   // slot 66, 0x00527810
    virtual void ClearCutsceneRunning(); // slot 67, 0x00527820
    virtual bool IsCutsceneRunning();    // slot 68, 0x00527830

    // Not virtual
    void ApplySceneLightQuality(Graphics::ISceneInstance *scene); // 0x005272F0
    void DrawOverlaySceneAndConsole();                            // 0x00527320
    void DrawVignette();                                          // 0x005277E0
    void WaitForRenderThread();                                   // 0x00527840
    void RenderScene(Graphics::ISceneInstance *scene);            // 0x00527E10
    void DrawGuiMovie(const GuiMovieEntry &entry);
    void DrawMixGui(const Multithreading::SynchSafePointer<Graphics::Texture> &texture);              // 0x00528090
    void DisplayMovies();                                                                             // 0x00528640
    bool DrawGuiMovies();                                                                             // 0x005287B0
    void RemoveOffscreenScene(Graphics::ISceneInstance *scene);                                       // 0x00528FB0
    void AddOffscreenScene(Graphics::ISceneInstance *scene);                                          // 0x00529520
    void BuildMixGuiQuad();                                                                           // 0x00529530
    void BuildVignetteMesh();                                                                         // 0x005297B0
    void DeferDelete(Math::Float4 *obj);                                                              // 0x00529C00
    void FlushDeferredDeletes();                                                                      // 0x00529C20
    void TickScene(Graphics::ISceneInstance *scene, bool tickFaces, bool stepWorld, bool frameFirst); // 0x0052A090
    void HandleDeviceEvents();                                                                        // 0x0052A210

    static bool s_worldVisible;                           // 0x00BF733F
    static GuiMovieEntry s_nullMixGuiMovie;               // 0x00BF....
    static Graphics::ISceneInstance *s_lastRenderedScene; // 0x00C31684 (written by RenderScene)

    ECBase::ECDynArray<Graphics::IBaseObject *> objects; // +0x04
    bool pillarboxOn;                                    // +0x14
    char pad15[3];
    Multithreading::Mutex mutex18; // +0x18
    int unk38;
    float frameSeconds;                                             // +0x3C
    double applicationTime;                                         // +0x40
    double sceneTime;                                               // +0x48
    int windowWidth;                                                // +0x50
    int windowHeight;                                               // +0x54
    Graphics::ISceneInstance *currentScene;                         // +0x58
    Renderer::Renderer *renderer;                                   // +0x5C
    Renderer::Renderer *overlay60;                                  // +0x60
    ECBase::ECDynArray<Graphics::ISceneInstance *> offscreenScenes; // +0x64
    ECBase::ECString str74;                                         // +0x74
    Multithreading::Event event90;                                  // +0x90
    ECBase::ECString screenshotSequence;                            // +0x94
    int screenshotSequenceFrame;                                    // +0xB0
    Graphics::GraphicsDriver *directDriver;                         // +0xB4
    Renderer::ThreadedGraphicsDriver *threadedDriver;               // +0xB8
    Graphics::GraphicsDriver *renderThreadDriver;                   // +0xBC
    Graphics::GraphicsDriver *submitDriver;                         // +0xC0
    bool isFullScreen;                                              // +0xC4
    bool f_c5;                                                      // +0xC5
    bool useTextureInfix;                                           // +0xC6
    bool characterLightRig;                                         // +0xC7
    unsigned char defaultPoolTextures;                              // +0xC8
    bool cutsceneRunning;                                           // +0xC9
    unsigned char applicationTimePaused;                            // +0xCA
    bool deviceReady;                                               // +0xCB
    char padCC[4];
    ECBase::ECString defaultSubmissionQueue; // +0xD0
    bool rendererReloadRequested;            // +0xEC
    bool displayModeChanged;                 // +0xED
    char padEE[2];
    Renderer::ScaleformRenderer *scaleformRenderer;     // +0xF0
    DefaultSet<GuiMovieEntry> guiMovies;                // +0xF4
    Graphics::MaterialObjectInstance *objD;             // +0x104
    Graphics::Batch *objE;                              // +0x108
    Graphics::MaterialObjectInstance *vignetteMaterial; // +0x10C
    Graphics::Batch *vignetteMesh;                      // +0x110
    bool gameRenderingFlag;                             // +0x114
    bool f_115;                                         // +0x115
    char pad116[2];
    Renderer::RenderCommandProcessorTask *renderCommandTask; // +0x118
    ECBase::ECDynArray<IGameRenderOperation *> vecRange;     // +0x11C
    ECBase::ECString screenshotName;                         // +0x12C
    int screenshotImageFormat;                               // +0x148
    int screenshotCaptureMode;                               // +0x14C
    ECFileAccess::ImageTextInfo *screenshotImageInfo;        // +0x150
    unsigned char hideInterface;                             // +0x154
    char pad155[3];
    Renderer::SubmissionQueueNULL *nullSubmissionQueue; // +0x158 (StartRenderer, StopRenderer)
    ECBase::ECDynArray<unsigned int> vec15C;            // +0x15C
    bool loadingScreenOn;                               // +0x16C
    char pad16D[3];
    UpdateAndRenderLoadingGUITask *loadingTask;         // +0x170
    ECBase::ECDynArray<Math::Float4 *> deferredDeletes; // +0x174
};
} // namespace Eclipse
