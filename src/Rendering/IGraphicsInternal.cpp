#include "IntLimits.h"
#include "Eclipse/IGraphicsInternal.h"

#include "CClientExoApp.h"
#include "Console/Console.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "EC/WorldTimer.h"
#include "ECMemory/Pools.h"
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#include "EclipseGame.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/ScaleformManager.h"
#include "IGameRenderOperation.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "Renderer/Renderer.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/ShaderParameter.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/SubmissionQueueNULL.h"
bool IsLogSuppressed();
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "ResourceHandle.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"
#include "Graphics/DisplaySettings.h"
#include "GFxMovieView.h"
#include "GuiMovieRef.h"
#include "Graphics/TextureInternal.h"
#include <intrin.h>

void __cdecl FUN_00542970(bool value); // 0x00542970, the setter for the graphics option at 0x00BF7B74

unsigned char g_gameRenderingEnabled;
extern ECBase::ECString g_emptyString;
unsigned int g_streamingThreadId = 0xffffffff;
Graphics::MaterialPass *g_lastAppliedMaterialPass;
extern const double g_aspectRatioSixteenByNine = 1.7777778f;
GUI::ScaleformManager *g_scaleformManager;
extern bool g_multiProcessorMode;
bool g_fullscreen;

namespace Multithreading
{
unsigned int GetCurrentThreadId();
}

namespace Renderer
{
void *__cdecl GetViewState();
void __cdecl SelectDepthPath();
void __cdecl BindMainRenderTarget(unsigned char flag);
void __cdecl SetRenderTarget(void *, unsigned int);
void ShutdownUmbra();
void ReleaseDriverManagerObject();
void SetLowEndHardwareMode(bool enabled);
void AutoDetectVideoSettings();
void InitUmbra(bool toolset);
Renderer *CreateRenderer(Graphics::GraphicsDriver *, void *, void *, int, int, int, int, int, int, int, bool);
Renderer *CreateOverlayRenderer(Renderer *);
} // namespace Renderer

namespace Graphics
{
void SetForceSimplePixelShader(bool value);
void __cdecl SelectRenderThreadDriver(bool threaded);
} // namespace Graphics

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);
void AdvanceFrameStamp();
void ShutdownPrimitives();
void CreateParticleVertexPools();
void DestroyParticleVertexPools();
void InitializePrimitives(Graphics::GraphicsDriver *driver, int font, int segments);
void __cdecl ResetParticleVertexPools();
void *__cdecl CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, bool physics, int ownerId,
                                 bool flagA, bool flagB, float lifetime);
Graphics::IBaseObject *__cdecl CreateTriangleMeshPrimitive(int primitiveType, std::vector<float> *points,
                                                           ECBase::ECDynArray<unsigned int> *colours, bool physics);
} // namespace GraphicsStructures

namespace TexManager
{
void EnableAsyncLoading();
void EnableTexturePool();
} // namespace TexManager

static __forceinline Graphics::MaterialObjectInstance *CreateMaterial(Graphics::MaterialObjectManager *manager,
                                                                      const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void SetClearFlags(Renderer::Renderer *renderer, const unsigned &flags)
{
    renderer->SetClearFlags(const_cast<unsigned *>(&flags));
}

static __forceinline Graphics::ICamera *SceneCameraOf(Graphics::ISceneInstance *scene)
{
    return static_cast<Graphics::ICamera *>(scene->GetCamera());
}

static __forceinline Graphics::ISceneInstance *OverlaySceneOf(Graphics::ICamera *camera)
{
    // Slot 22 returns the overlay scene, but ICamera::vf58 currently declares a
    // void return.
    typedef Graphics::ISceneInstance *(__thiscall * GetOverlayScene)(Graphics::ICamera *);
    return reinterpret_cast<GetOverlayScene>((*reinterpret_cast<void ***>(camera))[22])(camera);
}

static __forceinline int ObjectCount(const ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return static_cast<int>(objects.size());
}

static __forceinline Graphics::IBaseObject **ObjectBegin(ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return ObjectCount(objects) ? &*objects.begin() : 0;
}

static __forceinline Graphics::IBaseObject **ObjectEnd(ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return ObjectCount(objects) ? &*(objects.end() - 1) + 1 : 0;
}

// FUNCTION: 0x005272A0 Eclipse::IGraphics::~IGraphics
// FUNCTION: 0x005272F0
void Eclipse::IGraphicsInternal::ApplySceneLightQuality(Graphics::ISceneInstance *scene)
{
    void *manager = scene->GetManager(1);
    if (manager != 0)
        ((Renderer::LightManagerDefault *)manager)->ApplyQuality();
}

// FUNCTION: 0x00527310
void Eclipse::IGraphicsInternal::SetClearColor(float *rgba)
{
    if (renderer != 0)
        renderer->SetClearColor(*reinterpret_cast<const Renderer::ClearColor *>(rgba));
}

// FUNCTION: 0x00527320
void Eclipse::IGraphicsInternal::DrawOverlaySceneAndConsole()
{
    g_lastAppliedMaterialPass = 0;
    Graphics::ISceneInstance *scene = OverlaySceneOf(SceneCameraOf(scene58));
    if (scene != 0)
    {
        Graphics::ICamera *view = SceneCameraOf(scene);
        if (scene->SubmitOverlayRenderables(view))
        {
            // The executable passes the renderer in ECX while applying this camera.
            typedef void(__thiscall * ApplyCamera)(Renderer::Renderer *, Graphics::ICamera *, void *);
            void **rendererTable = *reinterpret_cast<void ***>(overlay60);
            void *viewState = Renderer::GetViewState();
            reinterpret_cast<ApplyCamera>(rendererTable[0])(overlay60, view, viewState);

            Renderer::SubmissionQueue *queue = SceneCameraOf(scene)->GetSubmissionQueue(0);
            void **renderSlot = *reinterpret_cast<void ***>(queue) + 4;
            viewState = Renderer::GetViewState();
            typedef void(__thiscall * RenderQueue)(Renderer::SubmissionQueue *, void *);
            reinterpret_cast<RenderQueue>(*renderSlot)(queue, viewState);
        }
    }
    Console::Console *console = (Console::Console *)Console::Console::Get();
    console->Update();
}

// FUNCTION: 0x005273B0
void Eclipse::IGraphicsInternal::BeginPillarbox()
{
    if (scene58 != 0 && SceneCameraOf(scene58) != 0)
    {
        unsigned height = field54;
        if (height > 0)
        {
            unsigned w = field50;
            float h = (float)height;
            float r = (float)w / h;
            if (r > g_aspectRatioSixteenByNine)
            {
                pillarboxOn = 1;
                int width = (int)(h * 16.0 / 9.0);
                int x = (int)(w >> 1) - width / 2;
                Graphics::ICamera *t = SceneCameraOf(scene58);
                t->SetViewport(x, 0, width, height);
                if (fieldF0 != 0)
                {
                    fieldF0->useFixedViewport = 1;
                    fieldF0->fixedViewportLeft = x;
                    fieldF0->fixedViewportTop = 0;
                    fieldF0->width = width;
                    fieldF0->height = height;
                }
                if (g_scaleformManager != 0)
                {
                    g_scaleformManager->UpdateAllLayouts();
                }
            }
        }
    }
}

// FUNCTION: 0x005274C0
void Eclipse::IGraphicsInternal::EndPillarbox()
{
    if (pillarboxOn != 0)
    {
        if (scene58 != 0)
        {
            if (SceneCameraOf(scene58) != 0)
            {
                Graphics::ICamera *t = SceneCameraOf(scene58);
                t->SetViewport(0, 0, field50, field54);
            }
        }
        if (fieldF0 != 0)
        {
            fieldF0->useFixedViewport = 0;
        }
        if (g_scaleformManager != 0)
        {
            g_scaleformManager->UpdateAllLayouts();
        }
        pillarboxOn = 0;
    }
}

// FUNCTION: 0x00527520
Graphics::ISceneInstance *Eclipse::IGraphicsInternal::CreateScene()
{
    return Graphics::ISceneInstance::Create(false);
}

// FUNCTION: 0x00527530
void *Eclipse::IGraphicsInternal::CreateSceneCamera(void *name)
{
    return new GraphicsStructures::SceneCamera(static_cast<const ECBase::ECString *>(name), false, 0);
}

// FUNCTION: 0x005275B0
void Eclipse::IGraphicsInternal::DestroyScene(Graphics::ISceneInstance *scene)
{
    Graphics::ISceneInstance::Destroy(scene);
}

// FUNCTION: 0x005275C0
void *Eclipse::IGraphicsInternal::CreateModelNodeFromFile(void *name, void *a2, void *a3, int a4, int a5, int a6)
{
    void *result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId)
    {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            name, a2, (Graphics::IBaseObject *)a3, GetMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    }
    else
    {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(name, a2, (int)a3, a4, a5, a6);
    }
    if (result != 0)
        return result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId)
    {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            (void *)&(*(const ECBase::ECString *)name + L".mmh"), a2, (Graphics::IBaseObject *)a3, GetMaxInt(),
            ECMemory::GetCurrentPoolId(), a4, a5, a6);
    }
    else
    {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            (void *)&(*(const ECBase::ECString *)name + L".mmh"), a2, (int)a3, a4, a5, a6);
    }
    return result;
}

// FUNCTION: 0x00527750
void Eclipse::IGraphicsInternal::SetFlag_BF7B74(bool value)
{
    FUN_00542970(value);
}

// FUNCTION: 0x00527760
void Eclipse::IGraphicsInternal::SetSimplePixelShaders(bool value)
{
    Graphics::SetForceSimplePixelShader(value);
}

// FUNCTION: 0x00527770
void Eclipse::IGraphicsInternal::SetFlag_0xC6(bool value)
{
    f_c6 = value;
}

// FUNCTION: 0x00527780
void Eclipse::IGraphicsInternal::SetFlag_0xC7(bool value)
{
    f_c7 = value;
}

// FUNCTION: 0x00527790
ECBase::ECString &Eclipse::IGraphicsInternal::SetString_0xD0(const ECBase::ECString &value)
{
    return strD0 = value;
}

// FUNCTION: 0x005277A0
void *Eclipse::IGraphicsInternal::GetMoviePlayer()
{
    return renderer->GetMoviePlayer();
}

// FUNCTION: 0x005277B0
void Eclipse::IGraphicsInternal::SetCurrentScene(Graphics::ISceneInstance *scene)
{
    scene58 = scene;
    ApplyLightQuality();
}

// FUNCTION: 0x005277D0
void *Eclipse::IGraphicsInternal::GetDisplayEnumerator()
{
    return D3DDriver::D3DGraphicsDriverManager::Get()->BuildExternalDeviceCaps();
}

// FUNCTION: 0x005277E0
void Eclipse::IGraphicsInternal::DrawVignette()
{
    vignetteMaterial->Render(vignetteMesh, Renderer::GetViewState(), reinterpret_cast<void *>(1));
}

// FUNCTION: 0x00527810
void Eclipse::IGraphicsInternal::SetCutsceneRunning()
{
    f_c9 = 1;
}

// FUNCTION: 0x00527820
void Eclipse::IGraphicsInternal::ClearCutsceneRunning()
{
    f_c9 = 0;
}

// FUNCTION: 0x00527830
bool Eclipse::IGraphicsInternal::IsCutsceneRunning()
{
    return f_c9;
}

// FUNCTION: 0x00527840
void Eclipse::IGraphicsInternal::WaitForRenderThread()
{
    if (unk118 != 0)
        unk118->DrainAndReset();
}

// FUNCTION: 0x00527850
void Eclipse::IGraphicsInternal::SetLoadingScreenRendering(bool on)
{
    static bool s_loadingScreenRenderingEnabled = true;
    if (s_loadingScreenRenderingEnabled && loadingScreenOn != on)
    {
        loadingScreenOn = on;
        if (!on && loadingTask != 0)
        {
            if (EclipseGame::Get() != 0)
            {
                if (EclipseGame::Get()->shutdownStarted == 0)
                    loadingTask->WaitUntilFinished();
            }
        }
    }
}

// FUNCTION: 0x00527A70
void Eclipse::IGraphicsInternal::SetWindowSize(int width, int height)
{
    field50 = width;
    field54 = height;
    if (scene58 != 0 && scene58->GetCamera() != 0)
    {
        Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene58->GetCamera());
        camera->SetViewport(0, 0, width, height);
    }
    static_cast<Console::Console *>(Console::Console::Get())->SetViewportHeight(height);
}

// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void *effect)
{
    GetRenderer()->AddFrameBufferEffect(effect);
}

// FUNCTION: 0x00527AE0
void Eclipse::IGraphicsInternal::RemoveFrameBufferEffect(void *effect)
{
    GetRenderer()->RemoveFrameBufferEffect(effect);
}

// FUNCTION: 0x00527B00
void Eclipse::IGraphicsInternal::RequestRendererReload()
{
    rendererReloadRequested = true;
}

// FUNCTION: 0x00527B10
void Eclipse::IGraphicsInternal::EnableGameRendering()
{
    gameRenderingFlag = 1;
    g_gameRenderingEnabled = 1;
    TexManager::EnableAsyncLoading();
    TexManager::EnableTexturePool();
}

// FUNCTION: 0x00527B30
bool Eclipse::IGraphicsInternal::ChangeDisplayMode(void *hwnd, int height, int width, bool fullscreen)
{
    WaitForRenderThread();
    int curW = field50;
    int curH = field54;
    if (height == -1)
    {
        fullscreen = f_c4;
        height = curH;
        width = curW;
    }
    typedef bool(__thiscall * Attach)(Renderer::Renderer *, void *, int *, int *, bool);
    bool result = (*reinterpret_cast<Attach **>(renderer))[5](renderer, hwnd, &width, &height, !fullscreen);
    if (result == true)
    {
        SceneCameraOf(scene58)->SetViewport(0, 0, width, height);
        static_cast<Console::Console *>(Console::Console::Get())->SetViewportHeight(height);
        Renderer::Renderer::CreateMainRenderTarget(3);
        MarkMixGuiMoviesDirty();
        g_fullscreen = fullscreen;
        f_c4 = fullscreen;
        DisplaySettings settings = directDriver->GetDisplaySettings();
        field50 = settings.width;
        field54 = settings.height;
        if (GetMoviePlayer() != 0)
            static_cast<Renderer::MoviePlayerInternal *>(GetMoviePlayer())->OnDeviceReset();
        Renderer::SelectDepthPath();
        bool success = static_cast<volatile bool &>(result);
        fieldED = success;
        return success;
    }
    SetWindowSize(curW, curH);
    field50 = curW;
    field54 = curH;
    fieldED = result;
    return result;
}

// FUNCTION: 0x00527C70
bool Eclipse::IGraphicsInternal::StopRenderer()
{
    Renderer::ShadowMaps::Shutdown();
    Renderer::ShutdownUmbra();
    if (field158 != 0)
    {
        delete static_cast<Renderer::SubmissionQueueNULL *>(field158);
        field158 = 0;
    }
    if (fieldF0 != 0)
    {
        fieldF0->ReleaseShaders();
        fieldF0->Release();
        fieldF0 = 0;
    }
    if (objE != 0)
    {
        submitDriver->DestroyBatch(static_cast<Graphics::Batch *>(objE));
        objE = 0;
    }
    if (objD != 0)
    {
        delete static_cast<Graphics::MaterialObjectInstance *>(objD);
        objD = 0;
    }
    if (vignetteMesh != 0)
    {
        submitDriver->DestroyBatch(static_cast<Graphics::Batch *>(vignetteMesh));
        vignetteMesh = 0;
    }
    if (vignetteMaterial != 0)
    {
        delete vignetteMaterial;
        vignetteMaterial = 0;
    }
    GraphicsStructures::ShutdownPrimitives();
    GraphicsStructures::DestroyParticleVertexPools();
    if (overlay60 != 0)
        Renderer::Renderer::Destroy(overlay60);
    if (scene58 != 0)
    {
        Graphics::ISceneInstance::Destroy(scene58);
        scene58 = 0;
    }
    if (renderer != 0)
        Renderer::Renderer::Destroy(renderer);
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0)
        GraphicsStructures::GraphicsStructuresManager::Get()->ReleaseDeviceResources();
    Graphics::MaterialManager::Get()->ReleaseAll();
    Renderer::FrameBufferEffects::Shutdown();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
    Multithreading::SynchSafeDeleteQueue::Get()->flag = true;
    TexManager::TextureManager::DestroyInstance();
    renderThreadDriver = 0;
    submitDriver = 0;
    D3DDriver::D3DGraphicsDriverManager::Get()->ReleaseDriver();
    if (threadedDriver != 0)
        delete threadedDriver;
    Renderer::ReleaseDriverManagerObject();
    GraphicsStructures::GraphicsStructuresManager::Destroy();
    D3DDriver::D3DGraphicsDriverManager::Get()->Shutdown();
    Graphics::MaterialObjectManager::Get()->Clear();
    return true;
}

// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(const Math::Vector4f *position)
{
    scene58->SetPlayerPosition(position);
}

// FUNCTION: 0x00527E10
void Eclipse::IGraphicsInternal::RenderScene(Graphics::ISceneInstance *scene)
{
    static Graphics::ISceneInstance *volatile s_lastRenderedScene;
    Graphics::ISceneInstance *old = scene58;
    scene58 = scene;
    s_lastRenderedScene = scene;
    void *camera = scene->GetCamera();
    Renderer::Renderer *r = (Renderer::Renderer *)scene->offscreenTarget;

    if (camera != 0)
    {
        if (r != 0)
        {
            r->BeginRender(camera);
            r->Clear();
        }
        scene->DrawScene();
        scene->FinishDraw();
        if (r != 0)
            r->EndRender(camera);
    }
    scene->ClearDrawFlag();
    scene58 = old;
}

// FUNCTION: 0x00527E90
void Eclipse::IGraphicsInternal::PresentRect(void *a, void *b, void *c, void *d, void *e)
{
    renderer->PresentSurfaceRect(reinterpret_cast<int>(a), reinterpret_cast<int>(b), reinterpret_cast<int>(c),
                                 reinterpret_cast<int>(d), reinterpret_cast<int>(e));
}

// FUNCTION: 0x00527EA0
void *Eclipse::IGraphicsInternal::CreateDebugBox(void *min, void *max)
{
    return GraphicsStructures::CreateBoxPrimitive(reinterpret_cast<const Math::Vector4f *>(min),
                                                  reinterpret_cast<const Math::Vector4f *>(max), false, -1, false,
                                                  false, 10.0f);
}

// FUNCTION: 0x00527ED0
void *Eclipse::IGraphicsInternal::CreateDebugMesh(void *points)
{
    return GraphicsStructures::CreateTriangleMeshPrimitive(4, reinterpret_cast<std::vector<float> *>(points), 0, false);
}

// FUNCTION: 0x00527EF0
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateModelNode(const ECBase::ECString &model,
                                                                   const ECBase::ECString &name, int a3, int a4, int a5)
{
    if (g_streamingThreadId != static_cast<unsigned int>(-1))
    {
        if (Multithreading::GetCurrentThreadId() == g_streamingThreadId)
        {
            GraphicsStructures::GraphicsStructuresManager *manager =
                GraphicsStructures::GraphicsStructuresManager::Get();
            // The original resolves the slot before fetching the pool ID.
            typedef Graphics::IBaseObject *(__thiscall * CreateDirect)(
                GraphicsStructures::GraphicsStructuresManager *, const ECBase::ECString *, const ECBase::ECString *,
                int, unsigned int, int, int, int, const ECBase::ECString *, const ECBase::ECString *, void *);
            CreateDirect *slot = *reinterpret_cast<CreateDirect **>(manager) + 4;
            return (*slot)(manager, &model, &name, GetMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5,
                           &g_emptyString, &g_emptyString, 0);
        }
    }
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GraphicsStructuresManager::Get();
    return static_cast<Graphics::IBaseObject *>(manager->CreateObjectFromArgs(const_cast<ECBase::ECString *>(&model),
                                                                              const_cast<ECBase::ECString *>(&name), a3,
                                                                              a4, a5, &g_emptyString, &g_emptyString));
}

// FUNCTION: 0x00527F90
void Eclipse::IGraphicsInternal::RequestScreenshot(void *request, bool deferred, bool hideInterfaceArg)
{
    if (deferred || hideInterfaceArg)
    {
        const Renderer::ShaderParameter &screenshot = *static_cast<const Renderer::ShaderParameter *>(request);
        screenshotName = screenshot.name;
        f148 = screenshot.imageFormat;
        f14C = screenshot.captureMode;
        f150 = reinterpret_cast<int>(screenshot.imageInfo);
        hideInterface = hideInterfaceArg;
    }
    else
    {
        Renderer::Renderer *r = renderer;
        if (r != 0)
            r->QueueScreenshot(*static_cast<const Renderer::ShaderParameter *>(request));
    }
}

// FUNCTION: 0x00528000
void Eclipse::IGraphicsInternal::SetScreenshotSequence(const ECBase::ECString &name)
{
    screenshotSequence = name;
    screenshotSequenceFrame = 0;
}

// FUNCTION: 0x00528030
void Eclipse::IGraphicsInternal::SetWorldVisible(bool visible)
{
    s_worldVisible = visible;
}

// FUNCTION: 0x00528040
void Eclipse::IGraphicsInternal::SetShadowsEnabled(bool enabled)
{
    Renderer::ShadowMaps::SetEnabled(enabled);
}

// FUNCTION: 0x00528050
void Eclipse::IGraphicsInternal::SetFrameEffectsEnabled(bool enabled)
{
    g_frameEffectsEnabled = enabled;
}

// FUNCTION: 0x00528060
void Eclipse::IGraphicsInternal::ForwardToRenderers(void *x)
{
    if (renderer != 0)
        renderer->CollectResourceFootprint(reinterpret_cast<int>(x));
    if (overlay60 != 0)
        overlay60->CollectResourceFootprint(reinterpret_cast<int>(x));
}

// FUNCTION: 0x00528090
void Eclipse::IGraphicsInternal::DrawMixGui(const void *arg)
{
    typedef void(__thiscall * SetTexture)(Graphics::GraphicsDriver *, void *, int);
    SetTexture *driverSlots = *reinterpret_cast<SetTexture **>(renderThreadDriver);
    ResourceHandle *handle = static_cast<ResourceHandle *>(const_cast<void *>(arg));
    driverSlots[0x11C / 4](renderThreadDriver,
                           static_cast<SmartData::Attribute<void *> *>(handle->GetDword_0x0())->Get(), 0);

    static_cast<Graphics::MaterialObjectInstance *>(objD)->Render(objE, Renderer::GetViewState(),
                                                                  reinterpret_cast<void *>(1));
    renderThreadDriver->SetTexture(0, 0);
}

// FUNCTION: 0x00528170
void *Eclipse::IGraphicsInternal::CreateModelNodeFromNames(void *names, void *a2, int a3, int a4, int a5)
{
    ECBase::ECDynArray<ECBase::ECString> *nameList = (ECBase::ECDynArray<ECBase::ECString> *)names;
    if (IsLogSuppressed())
    {
        ECBase::ECString combined;
        for (unsigned int i = 0; i < nameList->size(); ++i)
        {
            combined = ((combined + L"[") + (*nameList)[i]) + L"] ";
        }
    }
    void *result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId)
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObjectDirect(names, a2, GetMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5);
    }
    else
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObject(names, *(const ECBase::ECString *)a2, a3, a4, a5);
    }
    return result;
}

// FUNCTION: 0x00528450
void Eclipse::IGraphicsInternal::ApplyLightQuality()
{
    unsigned i;
    if (scene58 != 0)
        ApplySceneLightQuality(scene58);
    for (i = 0; i < offscreenScenes.size(); i++)
    {
        Graphics::ISceneInstance *&p = offscreenScenes[i];
        if (p != 0)
        {
            ApplySceneLightQuality(offscreenScenes[i]);
        }
    }
}

// FUNCTION: 0x005284E0
void Eclipse::IGraphicsInternal::SaveScreenshots()
{
    if (renderer != 0 && directDriver != 0)
    {
        renderer->SaveQueuedScreenshots();
        for (unsigned i = 0; i < offscreenScenes.size(); ++i)
        {
            Graphics::ISceneInstance *scene = offscreenScenes[i];
            if (scene != 0)
            {
                Renderer::Renderer *r = (Renderer::Renderer *)scene->offscreenTarget;
                if (r != 0)
                    r->SaveQueuedScreenshots();
            }
        }
        if (screenshotSequence.length() > 0)
        {
            ECBase::ECString name;
            const wchar_t *src = screenshotSequence.c_str();
            ECBase::ECString::Format(&name, L"%ls%05i.tga", src, screenshotSequenceFrame);
            screenshotSequenceFrame = screenshotSequenceFrame + 1;
            Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
            RECT rect;
            rect.left = 0;
            rect.top = 0;
            rect.right = 0;
            rect.bottom = 0;
            // SaveToFile takes the rectangle by value and slot 11 returns the
            // surface.
            typedef int(__thiscall * GetSurface)(Renderer::Renderer *);
            typedef void(__thiscall * SaveSurface)(Graphics::GraphicsDriver *, int, const ECBase::ECString &, int, int,
                                                   RECT, int, int);
            (*reinterpret_cast<SaveSurface **>(drv))[84](
                drv, (*reinterpret_cast<GetSurface **>(renderer))[11](renderer), name, 1, 0, rect, 0, 0);
        }
    }
}

// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects()
{
    Graphics::IBaseObject **it = ObjectBegin(objects);
    while (it != ObjectEnd(objects))
    {
        scene58->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}

// FUNCTION: 0x00528FA0
void Eclipse::IGraphicsInternal::UnregisterObject(Graphics::IBaseObject *obj)
{
    objects.RemoveValue(obj);
}

// FUNCTION: 0x00528FB0
void Eclipse::IGraphicsInternal::RemoveOffscreenScene(Graphics::ISceneInstance *scene)
{
    offscreenScenes.RemoveValue(scene);
}

// FUNCTION: 0x00529510
void Eclipse::IGraphicsInternal::RegisterObject(Graphics::IBaseObject *obj)
{
    objects.push_back(obj);
}

// FUNCTION: 0x00529520
void Eclipse::IGraphicsInternal::AddOffscreenScene(Graphics::ISceneInstance *value)
{
    offscreenScenes.push_back(value);
}

// FUNCTION: 0x00529530
void Eclipse::IGraphicsInternal::BuildMixGuiQuad()
{
    if (objE != 0)
        submitDriver->DestroyBatch(static_cast<Graphics::Batch *>(objE));

    GraphicsStructures::VertexElement *elems = new GraphicsStructures::VertexElement[3];
    elems[2].stream = -1;
    elems[0].type = 3;
    elems[0].usage = 0;
    elems[0].method = 0;
    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].usageIndex = 0;
    elems[1].type = 1;
    elems[1].usage = 5;
    elems[1].method = 0;
    elems[1].offset = 0x10;
    elems[1].stream = 0;
    elems[1].usageIndex = 0;

    unsigned w = vf40();
    float hx = (float)(0.5 / (float)w);
    unsigned h = GetFrequency();
    float hy = (float)(0.5 / (float)h);

    struct Vertex
    {
        float x, y, z, w;
        float u, v;
    };
    Vertex vertices[4];
    for (int i = 0; i < 4; ++i)
    {
        vertices[i].z = 0.0f;
        vertices[i].w = 1.0f;
    }
    vertices[0].x = -1.0f;
    vertices[0].y = -1.0f;
    vertices[0].u = 0.0f + hx;
    vertices[0].v = 1.0f + hy;
    vertices[1].x = 1.0f;
    vertices[1].y = -1.0f;
    vertices[1].u = 1.0f + hx;
    vertices[1].v = 1.0f + hy;
    vertices[2].x = -1.0f;
    vertices[2].y = 1.0f;
    vertices[2].u = 0.0f + hx;
    vertices[2].v = 0.0f + hy;
    vertices[3].x = 1.0f;
    vertices[3].y = 1.0f;
    vertices[3].u = 1.0f + hx;
    vertices[3].v = 0.0f + hy;
    Graphics::VertexRenderStream *buffer = directDriver->CreateVertexStream(vertices, 0x60, 2, 1, 0, 0);

    Renderer::VertexStreamEntry entry;
    entry.offset = 0;
    entry.byteOffset = 0;
    entry.stride = GraphicsStructures::GetVertexStride(elems);
    entry.stream = buffer;

    ECBase::ECDynArray<Renderer::VertexStreamEntry> v(0);
    v.push_back(entry);
    objE = directDriver->CreateBatch(&v, 4, 1, 0, elems, 0);
}

// FUNCTION: 0x005297B0
void Eclipse::IGraphicsInternal::BuildVignetteMesh()
{
    if (vignetteMesh != 0)
    {
        submitDriver->DestroyBatch(static_cast<Graphics::Batch *>(vignetteMesh));
    }

    GraphicsStructures::VertexElement *elements = new GraphicsStructures::VertexElement[3];
    elements[0].type = 3;
    elements[0].usage = 0;
    elements[0].method = 0;
    elements[0].offset = 0;
    elements[0].stream = 0;
    elements[0].usageIndex = 0;
    elements[1].type = 1;
    elements[1].usage = 5;
    elements[1].method = 0;
    elements[1].offset = 16;
    elements[1].stream = 0;
    elements[1].usageIndex = 0;
    elements[2].stream = -1;
    float vertices[48];
    vertices[2] = 0.0f;
    vertices[3] = 1.0f;
    vertices[9] = 1.0f;
    vertices[15] = 1.0f;
    vertices[21] = 1.0f;
    vertices[27] = 1.0f;
    vertices[33] = 1.0f;
    vertices[39] = 1.0f;
    vertices[45] = 1.0f;
    vertices[8] = 0.0f;
    vertices[14] = 0.0f;
    vertices[20] = 0.0f;
    vertices[26] = 0.0f;
    vertices[32] = 0.0f;
    vertices[38] = 0.0f;
    vertices[44] = 0.0f;
    vertices[0] = -1.0f;
    vertices[1] = 1.0f;
    vertices[4] = 0.0f;
    vertices[5] = 0.0f;
    vertices[6] = -0.5f;
    vertices[7] = 1.0f;
    vertices[18] = -0.5f;
    vertices[10] = 1.0f;
    vertices[17] = 1.0f;
    vertices[22] = 1.0f;
    vertices[23] = 1.0f;
    vertices[11] = 0.0f;
    vertices[16] = 0.0f;
    vertices[12] = -1.0f;
    vertices[13] = -1.0f;
    vertices[19] = -1.0f;
    vertices[24] = 0.5f;
    vertices[36] = 0.5f;
    vertices[25] = 1.0f;
    vertices[28] = 1.0f;
    vertices[30] = 1.0f;
    vertices[31] = 1.0f;
    vertices[40] = 1.0f;
    vertices[41] = 1.0f;
    vertices[42] = 1.0f;
    vertices[47] = 1.0f;
    vertices[29] = 0.0f;
    vertices[34] = 0.0f;
    vertices[35] = 0.0f;
    vertices[46] = 0.0f;
    vertices[37] = -1.0f;
    vertices[43] = -1.0f;

    Graphics::VertexRenderStream *verticesStream = directDriver->CreateVertexStream(vertices, 192, 2, 1, 0, 0);
    unsigned short indices[12] = {0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7};
    Graphics::IndexRenderStream *indexStream = directDriver->CreateIndexStream(indices, 24, 2, 0);

    Renderer::VertexStreamEntry stream;
    stream.offset = 0;
    stream.byteOffset = 0;
    stream.stride = GraphicsStructures::GetVertexStride(elements);
    stream.stream = verticesStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    vignetteMesh = directDriver->CreateIndexedBatch(indexStream, &streams, 12, 0, 0, 0, 0, elements, 8, 0, 0);
}

// FUNCTION: 0x00529C00
void Eclipse::IGraphicsInternal::DeferDelete(unsigned int obj)
{
    deferredDeletes.push_back(obj);
}

// FUNCTION: 0x00529C20
void Eclipse::IGraphicsInternal::FlushDeferredDeletes()
{
    deferredDeletes.DeleteAll(0);
}

// FUNCTION: 0x00529C70
bool Eclipse::IGraphicsInternal::StartRenderer(unsigned window, unsigned width, unsigned height, bool fullscreen,
                                               bool a5, int a6)
{
    GraphicsStructures::GraphicsStructuresManager::Create();
    directDriver = D3DDriver::D3DGraphicsDriverManager::Get()->AcquireGraphicsDriver(
        reinterpret_cast<HWND>(window), &width, &height, 0, !fullscreen, true, true, a5, 1, a6);
    if (!directDriver)
        return false;

    if (!directDriver->GetCapabilities()->SupportsShaderModel(2))
        return false;

    bool lowEnd = !directDriver->GetCapabilities()->SupportsShaderModel(3);
    Renderer::SetLowEndHardwareMode(lowEnd);
    Renderer::AutoDetectVideoSettings();

    threadedDriver = new Renderer::ThreadedGraphicsDriver(directDriver);
    renderThreadDriver = directDriver;
    if (g_multiProcessorMode)
        submitDriver = threadedDriver;
    else
        submitDriver = directDriver;

    Renderer::InitUmbra(gameRenderingFlag == 0);
    Renderer::FrameBufferEffects::Startup(directDriver, &g_emptyString);
    Renderer::ShadowMaps::Create();
    Graphics::MaterialManager::Get()->LoadStandardMaterials();
    GraphicsStructures::CreateParticleVertexPools();

    renderer =
        Renderer::CreateRenderer(directDriver, reinterpret_cast<void *>(window),
                                 &ECBase::ECString(L"MainRenderTexture"), width, height, 0, 0x21, 1, 1, 0, false);

    GraphicsStructures::Font *font = renderer->consoleFont;
    GraphicsStructures::InitializePrimitives(directDriver, reinterpret_cast<int>(font), 0xf);
    SetClearFlags(renderer, 3);

    DisplaySettings settings = directDriver->GetDisplaySettings();
    width = settings.width;
    height = settings.height;

    overlay60 = Renderer::CreateOverlayRenderer(renderer);
    if (!renderer)
        return false;

    SetWindowSize(width, height);
    g_fullscreen = fullscreen;
    f_c4 = fullscreen;

    if (gameRenderingFlag != 0)
    {
        field158 = new Renderer::SubmissionQueueNULL();
        fieldF0 = new Renderer::ScaleformRenderer();

        if (objD)
            delete static_cast<Graphics::MaterialObjectInstance *>(objD);
        Graphics::MaterialObjectManager *mom = Graphics::MaterialObjectManager::Get();
        objD = CreateMaterial(mom, L"MixGUI");

        if (vignetteMaterial)
            delete vignetteMaterial;
        vignetteMaterial = CreateMaterial(mom, L"VignetteGUI");

        BuildMixGuiQuad();
        BuildVignetteMesh();

        if (Multithreading::ThreadManager::Get()->IsMultithreaded())
        {
            unk118 = new Renderer::RenderCommandProcessorTask(
                static_cast<Renderer::ThreadedGraphicsDriver *>(threadedDriver));
            Multithreading::ThreadManager::Get()->QueueTask(unk118, 0);
        }
        else
        {
            unk118 = 0;
        }
    }

    Renderer::SelectDepthPath();
    return true;
}

// FUNCTION: 0x0052A090
void Eclipse::IGraphicsInternal::TickScene(Graphics::ISceneInstance *scene, bool tickFaces, bool stepWorld,
                                           bool frameFirst)
{
    Graphics::ISceneInstance *saved = scene58;
    scene58 = scene;
    Graphics::ISceneInstance *s = scene;
    GraphicsStructures::SceneCamera *camera = static_cast<GraphicsStructures::SceneCamera *>(s->GetCamera());
    Graphics::MaterialPass::ResetFrameStat();
    GraphicsStructures::AdvanceFrameStamp();
    s->PrepareFrame();
    s->BeginAnimationUpdate(camera->innerCamera);
    s->WaitAnimationUpdate();
    if (tickFaces)
    {
        FacialAnimation::FacialAnimationManager::Get()->Update(sceneTime);
        FacialAnimation::FacialAnimationManager::Get()->vf38();
    }
    s->UpdateObjects();
    if (stepWorld)
    {
        s->UpdatePhysics();
    }
    if (frameFirst)
    {
        WaitForRenderThread();
        FlushDeferredDeletes();
        Graphics::MaterialPass::ResetParameterPool();
    }
    s->BeginEmitterUpdate(camera->innerCamera);
    s->WaitEmitterUpdate();
    scene58 = saved;
}

// FUNCTION: 0x0052A150
void Eclipse::IGraphicsInternal::ResetDevice()
{
    WaitForRenderThread();
    int a = vf40();
    int b = GetFrequency();
    renderThreadDriver->SetDisplayMode(&a, &b, f_c4 == 0);
    if (fieldF0 != 0)
        fieldF0->LoadShaders();
    if (gameRenderingFlag)
    {
        BuildMixGuiQuad();
        BuildVignetteMesh();
    }
    IGameRenderOperation **begin;
    IGameRenderOperation **end;
    vecRange.GetRange(&begin, &end);
    IGameRenderOperation **it = begin;
    IGameRenderOperation **last = end;
    for (; it < last; ++it)
    {
        (*it)->Restore();
    }
    f_cb = true;
    f_115 = true;
    Renderer::SelectDepthPath();
}

// FUNCTION: 0x0052A210
void Eclipse::IGraphicsInternal::HandleDeviceEvents()
{
    if (rendererReloadRequested)
    {
        rendererReloadRequested = false;
        WaitForRenderThread();
        Renderer::Renderer *r = renderer;
        r->ResetDisplay();
        Renderer::ScaleformRenderer *s = fieldF0;
        if (s != 0)
            s->LoadShaders();
        r = renderer;
        f_c4 = r->IsFullScreen();
    }
    else
    {
        if (fieldED != true)
            goto after;
        Renderer::ScaleformRenderer *s = fieldF0;
        fieldED = false;
        if (s != 0)
            s->LoadShaders();
    }
    f_115 = true;
after:
    if (f_cb == false)
    {
        WaitForRenderThread();
        renderer->RecoverDevice();
        Renderer::ScaleformRenderer *s = fieldF0;
        if (s != 0)
            s->LoadShaders();
        if (gameRenderingFlag != 0)
        {
            BuildMixGuiQuad();
            BuildVignetteMesh();
        }
        IGameRenderOperation **range[2];
        vecRange.GetRange(&range[0], &range[1]);
        IGameRenderOperation **p = range[0];
        IGameRenderOperation **last = range[1];
        for (; p < last; ++p)
        {
            (*p)->Restore();
        }
        f_cb = true;
        f_115 = true;
    }
}

// FUNCTION: 0x0052A470
void Eclipse::IGraphicsInternal::UpdateFrame(bool stepWorld)
{
    if (g_clientExoApp != 0 && !loadingScreenOn)
    {
        if (loadingTask != 0)
            loadingTask->WaitUntilFinished();

        float delta;
        EclipseGame *game = EclipseGame::Get();
        float elapsed = game->timerB8->GetDeltaSeconds();
        if (elapsed > 0.1f)
            delta = 0.1f;
        else
        {
            game = EclipseGame::Get();
            delta = game->timerB8->GetDeltaSeconds();
        }

        CClientExoApp *app = g_clientExoApp;
        EC::WorldTimer *timer = g_clientExoApp->worldTimer;
        app->UpdateGUI(delta, timer->GetDeltaSeconds());
    }
    if (renderer->GetMoviePlayer() != 0 && renderer->GetMoviePlayer()->IsPlaying())
    {
        if (stepWorld)
        {
            bool simulationEnabled = scene58->IsPhysicsSimulationEnabled();
            scene58->SetPhysicsSimulationEnabled(false);
            scene58->UpdatePhysics();
            scene58->SetPhysicsSimulationEnabled(simulationEnabled);
        }
        WaitForRenderThread();
        Graphics::MaterialPass::ResetParameterPool();
        return;
    }

    GraphicsStructures::ResetParticleVertexPools();
    bool drawOnce = f_115;
    bool firstScene = true;
    for (unsigned int i = 0; i < offscreenScenes.size(); ++i)
    {
        Graphics::ISceneInstance *scene = offscreenScenes[i];
        if (drawOnce)
            scene->drawOnce = true;
        if (scene->IsActive())
        {
            TickScene(scene, false, false, firstScene);
            firstScene = false;
        }
    }
    TickScene(scene58, true, stepWorld, firstScene);
}

// FUNCTION: 0x0052A600
void Eclipse::IGraphicsInternal::RenderFrame(bool present)
{
    if (loadingScreenOn)
    {
        if (loadingTask == 0)
        {
            WaitForRenderThread();
            loadingTask = new UpdateAndRenderLoadingGUITask();
            Multithreading::ThreadManager::Get()->QueueTask(loadingTask, 0);
        }
        return;
    }
    if (loadingTask != 0)
    {
        Multithreading::ThreadManager::Get()->RemoveTask(loadingTask);
        delete loadingTask;
        loadingTask = 0;
    }
    Graphics::SelectRenderThreadDriver(false);
    HandleDeviceEvents();
    if (renderer->GetMoviePlayer() != 0 && renderer->GetMoviePlayer()->IsPlaying())
    {
        WaitForRenderThread();
        renderThreadDriver->BeginScene();
        DisplayMovies();
        renderer->RenderMovieFrame();
        Graphics::SelectRenderThreadDriver(true);
        Renderer::BindMainRenderTarget(0);
        DrawGuiMovies();
        DrawOverlaySceneAndConsole();
        renderThreadDriver->EndScene();
        SaveScreenshots();
        if (present)
            renderer->PresentSurface();
    }
    else
    {
        EndFrame(present);
    }
    Graphics::SelectRenderThreadDriver(false);
}

// FUNCTION: 0x0052AC20
Eclipse::IGraphicsInternal::IGraphicsInternal()
    : objects(0), pillarboxOn(false), mutex18(true, 0), offscreenScenes(0), str74(L"RenderComponent"), event90(0, 0),
      screenshotSequence(), f_c9(0), applicationTimePaused(0), f_cb(true), strD0(), fieldF0(0),
      guiMovies(GuiMovieEntry()), objD(0), objE(0), vignetteMaterial(0), vignetteMesh(0), gameRenderingFlag(0),
      f_115(false), unk118(0), vecRange(0), screenshotName(), hideInterface(0), field158(0), vec15C(0),
      loadingScreenOn(false), loadingTask(0), deferredDeletes(0)
{
    field50 = 0x400;
    field54 = 0x300;
    frameSeconds = 0.0f;
    overlay60 = 0;
    scene58 = 0;
    sceneTime = 0.0;
    renderer = 0;
    applicationTime = 0.0;
    directDriver = 0;
    threadedDriver = 0;
    renderThreadDriver = 0;
    submitDriver = 0;
    unk38 = 0;
    f_c4 = false;
    f_c5 = false;
    f_c6 = true;
    f_c7 = false;
    f_c8 = 0;
    rendererReloadRequested = false;
    fieldED = false;
    screenshotSequenceFrame = 0;
}

// FUNCTION: 0x0052AE10
void Eclipse::IGraphicsInternal::SetApplicationTimePaused(bool paused)
{
    applicationTimePaused = paused;
}

// FUNCTION: 0x0052AE20
Renderer::ScaleformRenderer *Eclipse::IGraphicsInternal::GetScaleformRenderer()
{
    return fieldF0;
}

// FUNCTION: 0x0052AE30
bool Eclipse::IGraphicsInternal::GetFlag_0xCB()
{
    return f_cb;
}

// FUNCTION: 0x0052AE40
void Eclipse::IGraphicsInternal::SetFlag_0xCB(bool value)
{
    f_cb = value;
}

// FUNCTION: 0x0052AE50
bool Eclipse::IGraphicsInternal::IsGameRenderingEnabled()
{
    return gameRenderingFlag;
}

// FUNCTION: 0x0052AE60
Graphics::ISceneInstance *Eclipse::IGraphicsInternal::GetCurrentScene()
{
    return scene58;
}

// FUNCTION: 0x0052AE70
bool Eclipse::IGraphicsInternal::IsFullScreen()
{
    return f_c4;
}

// FUNCTION: 0x0052AE80
void Eclipse::IGraphicsInternal::AdvanceApplicationTime(float dt)
{
    frameSeconds = dt;
    if (applicationTimePaused == 0)
        applicationTime = applicationTime + dt;
}

// FUNCTION: 0x0052AEA0
void Eclipse::IGraphicsInternal::SetSceneTime(double time)
{
    sceneTime = time;
}

// FUNCTION: 0x0052AEB0
void Eclipse::IGraphicsInternal::RemoveEndFrameTask(IGameRenderOperation *task)
{
    vecRange.RemoveValue(task);
}

// FUNCTION: 0x0052AED0
void Eclipse::IGraphicsInternal::AddEndFrameTask(IGameRenderOperation *task)
{
    vecRange.push_back(task);
}

// FUNCTION: 0x0052AEF0
Eclipse::IGraphicsInternal::~IGraphicsInternal()
{
    FlushDeferredDeletes();
}

#include "GUI/GUISystem.h"

unsigned char g_offscreenPassDisableFlag;
unsigned char g_finalScenePass;

// FUNCTION: 0x00528BB0
void Eclipse::IGraphicsInternal::EndFrame(bool present)
{
    static int s_scenesRendered;
    unsigned char fbFlagSaved;
    bool frameEffectsSaved;
    unsigned char dat1ead4Saved;
    bool shadowsWere;
    bool scenesFlag;
    unsigned int i;
    Graphics::ISceneInstance *scene;

    frameEffectsSaved = g_frameEffectsEnabled;
    shadowsWere = Renderer::ShadowMaps::IsEnabled();
    fbFlagSaved = (g_currentFrameBufferEffects != 0) ? g_currentFrameBufferEffects->enabled : 0;
    dat1ead4Saved = g_offscreenPassDisableFlag;
    Renderer::ShadowMaps::SetEnabled(0);
    g_frameEffectsEnabled = false;
    if (g_currentFrameBufferEffects != 0)
        g_currentFrameBufferEffects->enabled = 0;
    g_offscreenPassDisableFlag = 0;
    scenesFlag = f_115;
    f_115 = false;
    renderThreadDriver->BeginScene();
    TexManager::TextureManager::Get()->NoOp();

    for (i = 0; i < offscreenScenes.size(); ++i)
    {
        scene = offscreenScenes[i];
        if (scenesFlag)
            scene->drawOnce = 1;
        if (scene->IsActive())
        {
            ++s_scenesRendered;
            g_finalScenePass = 0;
            RenderScene(offscreenScenes[i]);
        }
    }

    Renderer::ShadowMaps::SetEnabled(shadowsWere);
    g_frameEffectsEnabled = frameEffectsSaved;
    if (g_currentFrameBufferEffects != 0)
        g_currentFrameBufferEffects->enabled = fbFlagSaved;
    g_offscreenPassDisableFlag = dat1ead4Saved;
    Renderer::ShadowMaps::Update(
        scene58, static_cast<Renderer::ICameraInternal *>(Renderer::ResolveCamera(scene58->GetCamera())));
    if (gameRenderingFlag == 0)
        renderer->Clear();
    renderer->BeginRender(scene58->GetCamera());
    if (s_worldVisible)
    {
        if (gameRenderingFlag != 0)
            g_finalScenePass = 1;
        RenderScene(scene58);
    }
    bool screenshotSaved = false;
    if (gameRenderingFlag != 0)
    {
        if (g_GUISystem->guiVisible != 0)
            DrawVignette();
        if (screenshotName.size() != 0)
        {
            if (renderer != 0)
            {
                renderer->QueueScreenshot(Renderer::ShaderParameter(screenshotName, f148, f14C,
                                                                    Renderer::ShaderParameter::Vec4I(), f150, 1, 4));
                SaveScreenshots();
                screenshotSaved = true;
                hideInterface = 0;
            }
            screenshotName = g_emptyString;
            f148 = 0;
            f14C = 0;
            f150 = 0;
        }
        DisplayMovies();
        if (renderer->GetSwapChain() != 0)
            renderThreadDriver->BindSwapSurface(renderer->GetSwapChain());
        DrawGuiMovies();
    }
    DrawOverlaySceneAndConsole();
    renderer->EndRender(scene58->GetCamera());
    {
        IGameRenderOperation **vbeg;
        IGameRenderOperation **vend;
        vecRange.GetRange(&vbeg, &vend);
        IGameRenderOperation **q = vbeg;
        IGameRenderOperation **end = vend;
        for (; q < end; q++)
        {
            if ((*q)->pending)
                (*q)->Execute();
        }
    }
    renderThreadDriver->EndScene();
    if (!screenshotSaved)
        SaveScreenshots();
    if (present)
        renderer->PresentSurface();
}

static __forceinline bool IsCurrentMovie(const DefaultSet<GuiMovieEntry>::Iterator &it)
{
    bool valid = static_cast<const volatile bool &>(it.second);
    _ReadWriteBarrier();
    return valid;
}

const GuiMovieEntry &DefaultSet<GuiMovieEntry>::Begin(Iterator &it)
{
    if (set.empty())
    {
        it.second = false;
        return *defaultValue;
    }
    it.first = set.begin();
    it.second = true;
    return *it.first;
}

static __forceinline bool BeginGuiMovies(DefaultSet<GuiMovieEntry> &movies, DefaultSet<GuiMovieEntry>::Iterator &it)
{
    movies.Begin(it);
    return IsCurrentMovie(it);
}

// The iterator update stays visible to the rendering loops in this unit.
const GuiMovieEntry &Eclipse::GuiMovieSet::Advance(Iterator &it)
{
    if (it.second)
    {
        ++it.first;
        if (it.first == set.end())
            it.second = false;
        else
            return *it.first;
    }
    return *defaultValue;
}

static __forceinline bool AdvanceGuiMovies(Eclipse::GuiMovieSet &movies, DefaultSet<GuiMovieEntry>::Iterator &it)
{
    movies.Advance(it);
    return IsCurrentMovie(it);
}

static __forceinline const GuiMovieEntry &CurrentGuiMovie(const DefaultSet<GuiMovieEntry> &movies,
                                                          const DefaultSet<GuiMovieEntry>::Iterator &it, bool valid)
{
    return valid ? *it.first : *movies.defaultValue;
}

__forceinline void Eclipse::IGraphicsInternal::DrawGuiMovie(const GuiMovieEntry &entry)
{
    if (entry.first->GetVisible())
    {
        if (entry.safePtr.IsValid())
            DrawMixGui(&entry.safePtr);
        else
            entry.first->Display();
    }
}

// FUNCTION: 0x005287B0
bool Eclipse::IGraphicsInternal::DrawGuiMovies()
{
    if (hideInterface)
        return true;
    if (fieldF0 == 0)
        return true;

    Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    driver->SetClearStencil(0);
    driver->Clear(4);
    Renderer::ScaleformRenderer *scaleform = fieldF0;
    scaleform->renderingToScreen = true;
    DefaultSet<GuiMovieEntry>::Iterator it;
    for (bool valid = BeginGuiMovies(guiMovies, it); valid; valid = AdvanceGuiMovies(guiMovies, it))
        DrawGuiMovie(CurrentGuiMovie(guiMovies, it, valid));
    return true;
}

// FUNCTION: 0x00528640
void Eclipse::IGraphicsInternal::DisplayMovies()
{
    static unsigned char s_suppressMovies;
    if (fieldF0 != 0 && hideInterface == 0 && s_suppressMovies == 0)
    {
        _ReadWriteBarrier();
        fieldF0->renderingToScreen = false;
        fieldF0->BeginFrame();
        DefaultSet<GuiMovieEntry>::Iterator it;
        for (bool valid = BeginGuiMovies(guiMovies, it); valid; valid = AdvanceGuiMovies(guiMovies, it))
        {
            const GuiMovieEntry &entry = CurrentGuiMovie(guiMovies, it, valid);
            if (entry.safePtr.IsValid() && entry.first->GetVisible() &&
                (entry.first->GetDirtyFlag(true) || entry.dirty))
            {
                Multithreading::SynchSafePointer<int> &ptr =
                    const_cast<Multithreading::SynchSafePointer<int> &>(entry.safePtr);
                SmartData::Attribute<Graphics::TextureInternal *> *attribute =
                    reinterpret_cast<SmartData::Attribute<Graphics::TextureInternal *> *>(ptr.Get());
                Graphics::RenderTarget *target =
                    static_cast<Graphics::RenderTarget *>(attribute->Get()->GetNativeTexture());
                Renderer::SetRenderTarget(target, 0);
                renderThreadDriver->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
                renderThreadDriver->SetClearStencil(0);
                renderThreadDriver->Clear(5);
                entry.first->Display();
                target->vf18();
                target->MarkUnbound();
            }
        }
    }
}

// FUNCTION: 0x00529B10
void Eclipse::IGraphicsInternal::RemoveGuiMovie(GPtr<GFxMovieView> movie)
{
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && movie.GetPtr() != 0)
    {
        DefaultSet<GuiMovieEntry>::Iterator it = guiMovies.Find(GuiMovieRef(movie).movie);
        guiMovies.Erase(it);
    }
}

bool Eclipse::IGraphicsInternal::s_worldVisible = true;

// FUNCTION: 0x0086B4C0
bool Eclipse::IGraphicsInternal::GetByte_0x16C()
{
    return loadingScreenOn;
}

int Eclipse::IGraphicsInternal::vf40()
{
    return field50;
}

// folded in the exe with Stub::GetDword_0x5C (0x00874E40)
Renderer::Renderer *Eclipse::IGraphicsInternal::GetRenderer()
{
    return renderer;
}

// folded in the exe with GraphicsStructures::StreamDataXMLBuilder::GetFrequency (0x00587390)
int Eclipse::IGraphicsInternal::GetFrequency()
{
    return field54;
}

// folded in the exe with FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition (0x0084D370)
void Eclipse::IGraphicsInternal::SetIgnoreVoicePosition(unsigned char flag)
{
    f_c8 = flag;
}

// folded in the exe with Stub::DeleteObject (0x00869960)
void Eclipse::IGraphicsInternal::vf30(void *object)
{
    delete static_cast<Graphics::ICamera *>(object);
}
