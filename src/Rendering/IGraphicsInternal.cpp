// The original translation unit of the object 0x00527280..0x0052BD90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/PrimitiveType.h"
#include "IntLimits.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CClientExoApp.h"
#include "Console/Console.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "EC/WorldTimer.h"
#include "ECMemory/PoolScope.h"
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#include "EclipseGame.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/Texture.h"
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

#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "Graphics/VertexRenderStream.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"
#include "Graphics/DisplaySettings.h"
#include "GFxMovieView.h"
#include "GuiMovieRef.h"
#include "Graphics/TextureInternal.h"
#include "GUI/GUISystem.h"
#include "Diagnostics.h"
#include "GraphicsStructures.h"
#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "TexManager.h"
#include "Graphics/GraphicsDriver.h"
#include "IGUISystem.h"
#include "GRenderer.h"
#include "Graphics/MaterialStateEntry.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include <vector>
#include "Math/Matrix4x4f.h"
#include "Graphics.h"
#include "Renderer/FrameBufferEffects.h"
#include "ECBase/ECDynArray.h"
#include "DefaultSet.h"
#include "GuiMovieEntry.h"
#include <algorithm>
#include <map>
#include <string>
#include "Resources.h"
#include "DefaultSetOps.h"

extern unsigned char g_gameRenderingEnabled;

extern ECBase::ECString g_emptyString;

unsigned int g_streamingThreadId = UINT_MAX;

Graphics::MaterialPass *g_lastAppliedMaterialPass;

GUI::ScaleformManager *g_scaleformManager;

bool g_multiProcessorMode;

bool g_fullscreen;

namespace Renderer
{
void __cdecl SelectDepthPath();

void __cdecl BindMainRenderTarget(unsigned char flag);

void __cdecl SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot);

void ShutdownUmbra();

void ReleaseDriverManagerObject();

void SetLowEndHardwareMode(bool enabled);

void AutoDetectVideoSettings();

void InitUmbra(bool toolset);

} // namespace Renderer

namespace Multithreading
{

void __cdecl Sleep(unsigned int ms);

} // namespace Multithreading
#undef Yield

namespace Eclipse
{
// DefaultSet<GuiMovieEntry>::Find's matcher for std::find_if (0x00528890, by value with its reference): the entry
// showing the movie it holds (operator() inline in the loop 0x005283E0)
struct SameMovie
{
    explicit SameMovie(const GPtr<GFxMovieView> &movie);
    bool operator()(const GuiMovieEntry &entry) const
    {
        return entry.first == movie;
    }
    GPtr<GFxMovieView> movie;
};
} // namespace Eclipse

// The set keeps the movies ordered by layer (the tree compares +0x04).
inline bool operator<(const GuiMovieEntry &left, const GuiMovieEntry &right)
{
    return left.layer < right.layer;
}

// FUNCTION: 0x005272A0 Eclipse::IGraphics::~IGraphics

// From
// src/GUI/0x005272D0_Eclipse_UpdateAndRenderLoadingGUITask_WaitUntilFinished.cpp
// FUNCTION: 0x005272D0
void Eclipse::UpdateAndRenderLoadingGUITask::WaitUntilFinished()
{
    while (!finished)
    {
        Multithreading::Yield();
    }
}

// FUNCTION: 0x005272F0
void Eclipse::IGraphicsInternal::ApplySceneLightQuality(Graphics::ISceneInstance *scene)
{
    Renderer::LightManagerDefault *manager = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
    if (manager != 0)
        manager->ApplyQuality();
}

// FUNCTION: 0x00527310
void Eclipse::IGraphicsInternal::SetClearColor(const Renderer::ClearColor *rgba)
{
    if (renderer != 0)
        renderer->SetClearColor(*rgba);
}

// FUNCTION: 0x00527320
void Eclipse::IGraphicsInternal::DrawOverlaySceneAndConsole()
{
    g_lastAppliedMaterialPass = 0;
    Graphics::ISceneInstance *scene = currentScene->GetCamera()->GetScene();
    if (scene != 0)
    {
        Graphics::ICamera *view = scene->GetCamera();
        if (scene->SubmitOverlayRenderables(view))
        {
            overlay60->ApplyCamera(view, Renderer::GetViewState());

            scene->GetCamera()->GetSubmissionQueue(0)->Render(Renderer::GetViewState());
        }
    }
    Console::Console *console = Console::Console::Get();
    console->Update();
}

// FUNCTION: 0x005273B0
void Eclipse::IGraphicsInternal::BeginPillarbox()
{
    if (currentScene != 0 && currentScene->GetCamera() != 0)
    {
        const unsigned height = windowHeight;
        if (height > 0)
        {
            const unsigned screenWidth = windowWidth;
            const float screenHeight = static_cast<float>(height);
            const float aspectRatio = screenWidth / screenHeight;
            if (aspectRatio > 16.0f / 9.0f)
            {
                pillarboxOn = 1;
                const int width = static_cast<int>(screenHeight * 16.0 / 9.0);
                const int centerX = screenWidth >> 1;
                const int x = centerX - width / 2;
                Graphics::ICamera *camera = currentScene->GetCamera();
                camera->SetViewport(x, 0, width, height);
                if (scaleformRenderer != 0)
                {
                    scaleformRenderer->useFixedViewport = 1;
                    scaleformRenderer->fixedViewportLeft = x;
                    scaleformRenderer->fixedViewportTop = 0;
                    scaleformRenderer->width = width;
                    scaleformRenderer->height = height;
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
        if (currentScene != 0)
        {
            if (currentScene->GetCamera() != 0)
            {
                Graphics::ICamera *camera = currentScene->GetCamera();
                camera->SetViewport(0, 0, windowWidth, windowHeight);
            }
        }
        if (scaleformRenderer != 0)
        {
            scaleformRenderer->useFixedViewport = 0;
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
Graphics::ICamera *Eclipse::IGraphicsInternal::CreateSceneCamera(ECBase::ECString *name)
{
    return new GraphicsStructures::SceneCamera(*name, false, 0);
}

// FUNCTION: 0x005275B0
void Eclipse::IGraphicsInternal::DestroyScene(Graphics::ISceneInstance *scene)
{
    Graphics::ISceneInstance::Destroy(scene);
}

static inline bool IsStreamingThread()
{
    return g_streamingThreadId != UINT_MAX && Multithreading::GetCurrentThreadId() == g_streamingThreadId;
}

// FUNCTION: 0x005275C0
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateModelNodeFromFile(ECBase::ECString *name,
                                                                           ECBase::ECString *effectName,
                                                                           Graphics::IBaseObject *crustTarget,
                                                                           int objectId, int actorObjectId,
                                                                           int groupsMask)
{
    Graphics::IBaseObject *result;
    if (IsStreamingThread())
    {
        result = GraphicsStructures::GetManager()->CreateCrustObjectDirect(
            name, effectName, crustTarget, GetMaxInt(), PoolIdTop(), objectId, actorObjectId, groupsMask);
    }
    else
    {
        result = GraphicsStructures::GetManager()->CreateCrustObject(name, effectName, crustTarget, objectId,
                                                                     actorObjectId, groupsMask);
    }
    if (result != 0)
        return result;
    if (IsStreamingThread())
    {
        result = GraphicsStructures::GetManager()->CreateCrustObjectDirect(
            &(*name + L".mmh"), effectName, crustTarget, GetMaxInt(), PoolIdTop(), objectId, actorObjectId, groupsMask);
    }
    else
    {
        result = GraphicsStructures::GetManager()->CreateCrustObject(&(*name + L".mmh"), effectName, crustTarget,
                                                                     objectId, actorObjectId, groupsMask);
    }
    return result;
}

// FUNCTION: 0x00527750
void Eclipse::IGraphicsInternal::SetAnimationEnabled(bool enabled)
{
    GraphicsStructures::SetAnimationEnabled(enabled);
}

// FUNCTION: 0x00527760
void Eclipse::IGraphicsInternal::SetSimplePixelShaders(bool value)
{
    Graphics::SetForceSimplePixelShader(value);
}

// FUNCTION: 0x00527770
void Eclipse::IGraphicsInternal::SetFlag_0xC6(bool value)
{
    useTextureInfix = value;
}

// FUNCTION: 0x00527780
void Eclipse::IGraphicsInternal::SetFlag_0xC7(bool value)
{
    characterLightRig = value;
}

// FUNCTION: 0x00527790
ECBase::ECString &Eclipse::IGraphicsInternal::SetString_0xD0(const ECBase::ECString &value)
{
    return defaultSubmissionQueue = value;
}

// FUNCTION: 0x005277A0
Graphics::IMoviePlayer *Eclipse::IGraphicsInternal::GetMoviePlayer()
{
    return renderer->GetMoviePlayer();
}

// FUNCTION: 0x005277B0
void Eclipse::IGraphicsInternal::SetCurrentScene(Graphics::ISceneInstance *scene)
{
    currentScene = scene;
    ApplyLightQuality();
}

// FUNCTION: 0x005277D0
IExternalDeviceCaps *Eclipse::IGraphicsInternal::GetDisplayEnumerator()
{
    return D3DDriver::D3DGraphicsDriverManager::Get()->BuildExternalDeviceCaps();
}

// FUNCTION: 0x005277E0
void Eclipse::IGraphicsInternal::DrawVignette()
{
    vignetteMaterial->Render(vignetteMesh, Renderer::GetViewState(), 1);
}

// FUNCTION: 0x00527810
void Eclipse::IGraphicsInternal::SetCutsceneRunning()
{
    cutsceneRunning = 1;
}

// FUNCTION: 0x00527820
void Eclipse::IGraphicsInternal::ClearCutsceneRunning()
{
    cutsceneRunning = 0;
}

// FUNCTION: 0x00527830
bool Eclipse::IGraphicsInternal::IsCutsceneRunning()
{
    return cutsceneRunning;
}

// FUNCTION: 0x00527840
void Eclipse::IGraphicsInternal::WaitForRenderThread()
{
    if (renderCommandTask != 0)
        renderCommandTask->DrainAndReset();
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

// FUNCTION: 0x005278B0
Graphics::GraphicsDriver *Graphics::GetDirectDriver(void)
{
    return g_graphics->directDriver;
}

// FUNCTION: 0x005278C0
Graphics::GraphicsDriver *__cdecl Graphics::GetCurrentDriver()
{
    unsigned int tid = Multithreading::GetCurrentThreadId();
    if (tid == g_graphicsThreadId)
        return g_graphics->renderThreadDriver;
    return g_graphics->directDriver;
}

// FUNCTION: 0x005278F0
Graphics::GraphicsDriver *Graphics::GetSubmitDriver()
{
    return g_graphics->submitDriver;
}

// FUNCTION: 0x00527900
void Graphics::SetMultiProcessorMode(bool multiProcessor)
{
    bool m = multiProcessor;
    Eclipse::IGraphicsInternal *g = g_graphics;
    g_multiProcessorMode = m;
    if (m)
    {
        g->submitDriver = g->threadedDriver;
        return;
    }
    g->submitDriver = g->directDriver;
}

// FUNCTION: 0x00527930
void __cdecl Graphics::SelectRenderThreadDriver(bool threaded)
{
    Eclipse::IGraphicsInternal *g = g_graphics;
    if (threaded && g_multiProcessorMode)
    {
        g->renderThreadDriver = g->threadedDriver;
        return;
    }
    g->renderThreadDriver = g->directDriver;
}

// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(ECBase::ECString n, int imageFormat, int captureMode, Vec4I crop,
                                           ECFileAccess::ImageTextInfo *imageInfo, bool saveAsynchronously, int a15)
    : name(n)
{
    this->crop.x = crop.x;
    this->crop.y = crop.y;
    this->crop.width = crop.z;
    this->crop.height = crop.w;
    this->imageFormat = imageFormat;
    this->captureMode = captureMode;
    this->imageInfo = imageInfo;
    this->saveAsynchronously = saveAsynchronously;
    unk3C = a15;
}

// FUNCTION: 0x00527A70
void Eclipse::IGraphicsInternal::SetWindowSize(int width, int height)
{
    windowWidth = width;
    windowHeight = height;
    if (currentScene != 0 && currentScene->GetCamera() != 0)
    {
        Graphics::ICamera *camera = currentScene->GetCamera();
        camera->SetViewport(0, 0, width, height);
    }
    Console::Console::Get()->SetViewportHeight(height);
}

// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(Renderer::FrameBufferEffect *effect)
{
    GetRenderer()->AddFrameBufferEffect(effect);
}

// FUNCTION: 0x00527AE0
void Eclipse::IGraphicsInternal::RemoveFrameBufferEffect(Renderer::FrameBufferEffect *effect)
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
bool Eclipse::IGraphicsInternal::ChangeDisplayMode(HWND__ *hwnd, int height, int width, bool fullscreen)
{
    WaitForRenderThread();
    int curW = windowWidth;
    int curH = windowHeight;
    if (height == -1)
    {
        fullscreen = isFullScreen;
        height = curH;
        width = curW;
    }
    bool result = renderer->AttachWindow(hwnd, &width, &height, !fullscreen);
    if (result == true)
    {
        currentScene->GetCamera()->SetViewport(0, 0, width, height);
        Console::Console::Get()->SetViewportHeight(height);
        Renderer::Renderer::CreateMainRenderTarget(3);
        MarkMixGuiMoviesDirty();
        g_fullscreen = fullscreen;
        isFullScreen = fullscreen;
        DisplaySettings settings = directDriver->GetDisplaySettings();
        windowWidth = settings.width;
        windowHeight = settings.height;
        if (GetMoviePlayer() != 0)
            GetMoviePlayer()->OnDeviceReset();
        Renderer::SelectDepthPath();
    }
    else
    {
        SetWindowSize(curW, curH);
        windowWidth = curW;
        windowHeight = curH;
    }
    displayModeChanged = result;
    return result;
}

// FUNCTION: 0x00527C70
bool Eclipse::IGraphicsInternal::StopRenderer()
{
    Renderer::ShadowMaps::Shutdown();
    Renderer::ShutdownUmbra();
    if (nullSubmissionQueue != 0)
    {
        delete nullSubmissionQueue;
        nullSubmissionQueue = 0;
    }
    if (scaleformRenderer != 0)
    {
        scaleformRenderer->OnDeviceLost();
        scaleformRenderer->Release();
        scaleformRenderer = 0;
    }
    if (objE != 0)
    {
        submitDriver->DestroyBatch(objE);
        objE = 0;
    }
    if (objD != 0)
    {
        delete objD;
        objD = 0;
    }
    if (vignetteMesh != 0)
    {
        submitDriver->DestroyBatch(vignetteMesh);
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
    if (currentScene != 0)
    {
        Graphics::ISceneInstance::Destroy(currentScene);
        currentScene = 0;
    }
    if (renderer != 0)
        Renderer::Renderer::Destroy(renderer);
    if (GraphicsStructures::GetManager() != 0)
        GraphicsStructures::GetManager()->ReleaseDeviceResources();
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
    GraphicsStructures::DestroyManager();
    D3DDriver::D3DGraphicsDriverManager::Get()->Shutdown();
    Graphics::MaterialObjectManager::Get()->Clear();
    return true;
}

// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(const Math::Vector4f *position)
{
    currentScene->SetPlayerPosition(position);
}

Graphics::ISceneInstance *Eclipse::IGraphicsInternal::s_lastRenderedScene;

// FUNCTION: 0x00527E10
void Eclipse::IGraphicsInternal::RenderScene(Graphics::ISceneInstance *scene)
{
    Graphics::ISceneInstance *old = currentScene;
    currentScene = scene;
    s_lastRenderedScene = scene;
    Graphics::ICamera *camera = scene->GetCamera();
    Renderer::Renderer *r = scene->offscreenTarget;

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
    currentScene = old;
}

// FUNCTION: 0x00527E90
void Eclipse::IGraphicsInternal::PresentRect(int a, int b, int c, int d, HWND__ *e)
{
    renderer->PresentSurfaceRect(a, b, c, d, e);
}

// FUNCTION: 0x00527EA0
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateDebugBox(Math::Vector4f *min, Math::Vector4f *max)
{
    return GraphicsStructures::CreateBoxPrimitive(min, max, false, -1, false, false, 10.0f);
}

// FUNCTION: 0x00527ED0
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateDebugMesh(std::vector<float> *points)
{
    return GraphicsStructures::CreateTriangleMeshPrimitive(4, points, 0, false);
}

// FUNCTION: 0x00527EF0
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateModelNode(const ECBase::ECString &model,
                                                                   const ECBase::ECString &name, int objectId,
                                                                   int actorObjectId, int groupsMask)
{
    if (IsStreamingThread())
    {
        return GraphicsStructures::GetManager()->CreateObjectDirect(&model, &name, GetMaxInt(), PoolIdTop(), objectId,
                                                                    actorObjectId, groupsMask, &g_emptyString,
                                                                    &g_emptyString, 0);
    }
    GraphicsStructures::GraphicsStructuresManager *manager = GraphicsStructures::GetManager();
    return manager->CreateObjectFromArgs(&model, &name, objectId, actorObjectId, groupsMask, &g_emptyString,
                                         &g_emptyString);
}

// FUNCTION: 0x00527F90
void Eclipse::IGraphicsInternal::RequestScreenshot(Renderer::ShaderParameter *request, bool deferred,
                                                   bool hideInterfaceArg)
{
    if (deferred || hideInterfaceArg)
    {
        const Renderer::ShaderParameter &screenshot = *request;
        screenshotName = screenshot.name;
        screenshotImageFormat = screenshot.imageFormat;
        screenshotCaptureMode = screenshot.captureMode;
        screenshotImageInfo = screenshot.imageInfo;
        hideInterface = hideInterfaceArg;
    }
    else
    {
        Renderer::Renderer *r = renderer;
        if (r != 0)
            r->QueueScreenshot(*request);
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
void Eclipse::IGraphicsInternal::ForwardToRenderers(Graphics::MemoryFootprintTally *x)
{
    if (renderer != 0)
        renderer->CollectResourceFootprint(x);
    if (overlay60 != 0)
        overlay60->CollectResourceFootprint(x);
}

// FUNCTION: 0x00528090
void Eclipse::IGraphicsInternal::DrawMixGui(const Multithreading::SynchSafePointer<Graphics::Texture> &texture)
{
    renderThreadDriver->SetTexture(texture.Get()->GetNativeTexture(), 0);
    objD->Render(objE, Renderer::GetViewState(), 1);
    renderThreadDriver->SetTexture(0, 0);
}

// FUNCTION: 0x00528100
GuiMovieRef::GuiMovieRef(GPtr<GFxMovieView> view) : movie(view)
{
}

// FUNCTION: 0x00528170
Graphics::IBaseObject *Eclipse::IGraphicsInternal::CreateModelNodeFromNames(
    ECBase::ECDynArray<ECBase::ECString> *nameList, const ECBase::ECString *objectName, int objectId, int actorObjectId,
    int groupsMask)
{
    if (IsLogSuppressed())
    {
        ECBase::ECString combined;
        for (unsigned int i = 0; i < nameList->size(); ++i)
        {
            combined = ((combined + L"[") + (*nameList)[i]) + L"] ";
        }
    }
    Graphics::IBaseObject *result;
    if (IsStreamingThread())
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GetManager();
        result = mgr->CreateMergeObjectDirect(nameList, objectName, GetMaxInt(), PoolIdTop(), objectId, actorObjectId,
                                              groupsMask);
    }
    else
    {
        GraphicsStructures::GraphicsStructuresManager *mgr = GraphicsStructures::GetManager();
        result = mgr->CreateMergeObject(nameList, *objectName, objectId, actorObjectId, groupsMask);
    }
    return result;
}

inline Eclipse::SameMovie::SameMovie(const GPtr<GFxMovieView> &movie) : movie(movie)
{
}

// FUNCTION: 0x00528380 DefaultSet<GuiMovieEntry>::Next

// FUNCTION: 0x005283E0 std::_Find_if<std::_Tree::iterator,Eclipse::SameMovie>

// FUNCTION: 0x00528450
void Eclipse::IGraphicsInternal::ApplyLightQuality()
{
    unsigned i;
    if (currentScene != 0)
        ApplySceneLightQuality(currentScene);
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
                Renderer::Renderer *r = scene->offscreenTarget;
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
            Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
            Graphics::Rect rect;
            rect.x = 0;
            rect.y = 0;
            rect.width = 0;
            rect.height = 0;
            drv->SaveToFile(renderer->GetSwapChain(), name, 1, 0, rect, 0, false);
        }
    }
}

static inline const GuiMovieEntry &CurrentGuiMovie(const DefaultSet<GuiMovieEntry> &movies,
                                                   const DefaultSet<GuiMovieEntry>::Iterator &it)
{
    return it.second ? *it.first : *movies.defaultValue;
}

// FUNCTION: 0x00528640
void Eclipse::IGraphicsInternal::DisplayMovies()
{
    static unsigned char s_suppressMovies;
    if (scaleformRenderer != 0 && hideInterface == 0 && s_suppressMovies == 0)
    {
        Renderer::ScaleformRenderer *const &scaleform = scaleformRenderer;
        scaleform->renderingToScreen = false;
        scaleform->BeginFrame();
        DefaultSet<GuiMovieEntry>::Iterator it;
        for (guiMovies.Begin(it); it.second; guiMovies.Next(it))
        {
            const GuiMovieEntry &entry = CurrentGuiMovie(guiMovies, it);
            if (entry.safePtr.IsValid() && entry.first->GetVisible() &&
                (entry.first->GetDirtyFlag(true) || entry.dirty))
            {
                Graphics::RenderTarget *target = entry.safePtr.Get()->GetNativeTexture()->GetNativeTexture();
                Renderer::SetRenderTarget(target, 0);
                renderThreadDriver->SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
                renderThreadDriver->SetClearStencil(0);
                renderThreadDriver->Clear(D3DCLEAR_TARGET | D3DCLEAR_STENCIL);
                entry.first->Display();
                target->vf18();
                target->MarkUnbound();
            }
        }
    }
}

inline void Eclipse::IGraphicsInternal::DrawGuiMovie(const GuiMovieEntry &entry)
{
    if (entry.first->GetVisible())
    {
        if (entry.safePtr.IsValid())
            DrawMixGui(entry.safePtr);
        else
            entry.first->Display();
    }
}

// FUNCTION: 0x005287B0
bool Eclipse::IGraphicsInternal::DrawGuiMovies()
{
    if (hideInterface)
        return true;
    if (scaleformRenderer)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
        driver->SetClearStencil(0);
        driver->Clear(D3DCLEAR_STENCIL);
        scaleformRenderer->renderingToScreen = true;
        DefaultSet<GuiMovieEntry>::Iterator it;
        for (guiMovies.Begin(it); it.second; guiMovies.Next(it))
        {
            DrawGuiMovie(CurrentGuiMovie(guiMovies, it));
        }
    }
    return true;
}

// FUNCTION: 0x00528890 std::find_if<std::_Tree::iterator,Eclipse::SameMovie>

// FUNCTION: 0x00528940
int Eclipse::UpdateAndRenderLoadingGUITask::Execute(float unused)
{
    Multithreading::Sleep(0x42);
    if (g_graphics->GetByte_0x16C())
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
                gs->Update(0.06599999964237213f, 0.06599999964237213f, 1);
        }
        Eclipse::IGraphicsInternal *gfx = g_graphics;
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        Graphics::GraphicsDriver *s = drv->GetWrappedDriver();
        s->Clear(D3DCLEAR_TARGET);
        s->BeginScene();
        if (gfx->GetScaleformRenderer() != 0)
        {
            gfx->GetScaleformRenderer()->BeginFrame();
        }
        gfx->DrawGuiMovies();
        s->EndScene();
        if (s->Present())
        {
            if (g_graphics->GetByte_0x16C())
            {
                return 2;
            }
        }
    }
    finished = true;
    return 3;
}

// FUNCTION: 0x00528A30
template <> template <> DefaultSet<GuiMovieEntry>::Iterator DefaultSet<GuiMovieEntry>::Find(GPtr<GFxMovieView> movie)
{
    __pragma(inline_depth(0)) Iterator found;
    __pragma(inline_depth()) found.first = std::find_if(set.begin(), set.end(), Eclipse::SameMovie(movie));
    if (found.first != set.end())
        found.second = true;
    return found;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int Eclipse::UpdateAndRenderLoadingGUITask::GetStageCount()
{
    return 1;
}

// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects()
{
    Graphics::IBaseObject **it = objects.Begin();
    while (it != objects.End())
    {
        currentScene->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}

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
    Renderer::ShadowMaps::Update(currentScene, Renderer::ResolveCamera(currentScene->GetCamera()));
    if (gameRenderingFlag == 0)
        renderer->Clear();
    renderer->BeginRender(currentScene->GetCamera());
    if (s_worldVisible)
    {
        if (gameRenderingFlag != 0)
            g_finalScenePass = 1;
        RenderScene(currentScene);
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
                renderer->QueueScreenshot(
                    Renderer::ShaderParameter(screenshotName, screenshotImageFormat, screenshotCaptureMode,
                                              Renderer::ShaderParameter::Vec4I(), screenshotImageInfo, 1, 4));
                SaveScreenshots();
                screenshotSaved = true;
                hideInterface = 0;
            }
            screenshotName = g_emptyString;
            screenshotImageFormat = 0;
            screenshotCaptureMode = 0;
            screenshotImageInfo = 0;
        }
        DisplayMovies();
        if (renderer->GetSwapChain() != 0)
            renderThreadDriver->BindSwapSurface(renderer->GetSwapChain());
        DrawGuiMovies();
    }
    DrawOverlaySceneAndConsole();
    renderer->EndRender(currentScene->GetCamera());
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

// FUNCTION: 0x00528F30
inline GuiMovieEntry::~GuiMovieEntry()
{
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

// FUNCTION: 0x00528FC0 std::_Destroy_range<GuiMovieEntry,std::allocator<GuiMovieEntry> >
// FUNCTION: 0x00529040 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::_Erase
// FUNCTION: 0x005290E0 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::erase

// Erases the element the iterator points at; the result is the next element (valid unless it is the end).
// FUNCTION: 0x005293D0
template <> DefaultSet<GuiMovieEntry>::Iterator DefaultSet<GuiMovieEntry>::Erase(Iterator &it)
{
    __pragma(inline_depth(0)) Iterator result;
    __pragma(inline_depth()) if (it.second)
    {
        it.second = false;
        Set::iterator position;
        Set::const_iterator &base = position;
        base = it.first;
        result.first = set.erase(position);
        if (result.first != set.end())
            result.second = true;
    }
    return result;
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

namespace
{
struct ScreenQuadVertex
{
    float x, y, z, w;
    float u, v;

    void Set(float px, float py, float tu, float tv)
    {
        x = px;
        y = py;
        u = tu;
        v = tv;
    }
};

} // namespace

static inline void SetScreenVertexElements(GraphicsStructures::VertexElement *elems)
{
    elems[0].type = D3DDECLTYPE_FLOAT4;
    elems[0].usage = D3DDECLUSAGE_POSITION;
    elems[0].method = D3DDECLMETHOD_DEFAULT;
    elems[0].offset = 0;
    elems[0].stream = 0;
    elems[0].usageIndex = 0;
    elems[1].type = D3DDECLTYPE_FLOAT2;
    elems[1].usage = D3DDECLUSAGE_TEXCOORD;
    elems[1].method = D3DDECLMETHOD_DEFAULT;
    elems[1].offset = offsetof(ScreenQuadVertex, u);
    elems[1].stream = 0;
    elems[1].usageIndex = 0;
}

// FUNCTION: 0x00529530
void Eclipse::IGraphicsInternal::BuildMixGuiQuad()
{
    if (objE != 0)
        submitDriver->DestroyBatch(objE);

    GraphicsStructures::VertexElement *elems = new GraphicsStructures::VertexElement[3];
    elems[2].stream = -1;
    SetScreenVertexElements(elems);
    unsigned w = vf40();
    float hx = 0.5f / w;
    unsigned h = GetFrequency();
    float hy = 0.5f / h;

    ScreenQuadVertex vertices[4];
    for (int i = 0; i < 4; ++i)
    {
        vertices[i].z = 0.0f;
        vertices[i].w = 1.0f;
    }
    vertices[0].Set(-1.0f, -1.0f, 0.0f + hx, 1.0f + hy);
    vertices[1].Set(1.0f, -1.0f, 1.0f + hx, 1.0f + hy);
    vertices[2].Set(-1.0f, 1.0f, 0.0f + hx, 0.0f + hy);
    vertices[3].Set(1.0f, 1.0f, 1.0f + hx, 0.0f + hy);
    Graphics::VertexRenderStream *buffer =
        directDriver->CreateVertexStream(vertices, sizeof(vertices), Graphics::UsageWriteOnly, 1, 0, 0);

    Renderer::VertexStreamEntry entry;
    entry.number = 0;
    entry.byteOffset = 0;
    entry.stride = GraphicsStructures::GetVertexStride(elems);
    entry.stream = buffer;

    ECBase::ECDynArray<Renderer::VertexStreamEntry> v(0);
    v.push_back(entry);
    objE = directDriver->CreateBatch(&v, 4, Graphics::PrimitiveTriangleStrip, 0, elems, 0);
}

// FUNCTION: 0x005297B0
void Eclipse::IGraphicsInternal::BuildVignetteMesh()
{
    if (vignetteMesh != 0)
    {
        submitDriver->DestroyBatch(vignetteMesh);
    }

    GraphicsStructures::VertexElement *elements = new GraphicsStructures::VertexElement[3];
    SetScreenVertexElements(elements);
    elements[2].stream = -1;
    ScreenQuadVertex vertices[8];
    for (int i = 0; i < 8; ++i)
    {
        vertices[i].z = 0.0f;
        vertices[i].w = 1.0f;
    }
    vertices[0].Set(-1.0f, 1.0f, 0.0f, 0.0f);
    vertices[1].Set(-0.5f, 1.0f, 1.0f, 0.0f);
    vertices[2].Set(-1.0f, -1.0f, 0.0f, 1.0f);
    vertices[3].Set(-0.5f, -1.0f, 1.0f, 1.0f);
    vertices[4].Set(0.5f, 1.0f, 1.0f, 0.0f);
    vertices[5].Set(1.0f, 1.0f, 0.0f, 0.0f);
    vertices[6].Set(0.5f, -1.0f, 1.0f, 1.0f);
    vertices[7].Set(1.0f, -1.0f, 0.0f, 1.0f);

    Graphics::VertexRenderStream *verticesStream =
        directDriver->CreateVertexStream(vertices, sizeof(vertices), Graphics::UsageWriteOnly, 1, 0, 0);
    unsigned short indices[12] = {0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7};
    Graphics::IndexRenderStream *indexStream =
        directDriver->CreateIndexStream(indices, sizeof(indices), Graphics::UsageWriteOnly, Graphics::IndexFormat16);

    Renderer::VertexStreamEntry stream;
    stream.number = 0;
    stream.byteOffset = 0;
    stream.stride = GraphicsStructures::GetVertexStride(elements);
    stream.stream = verticesStream;
    ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
    streams.push_back(stream);
    vignetteMesh = directDriver->CreateIndexedBatch(indexStream, &streams, 12, Graphics::PrimitiveTriangleList, 0, 0, 0,
                                                    elements, 8, 0, 0);
}

// FUNCTION: 0x00529B10
inline void Eclipse::IGraphicsInternal::RemoveGuiMovie(GPtr<GFxMovieView> movie)
{
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId && movie.GetPtr() != 0)
    {
        DefaultSet<GuiMovieEntry>::Iterator it = guiMovies.Find(GuiMovieRef(movie).movie);
        guiMovies.Erase(it);
    }
}

// FUNCTION: 0x00529C00
void Eclipse::IGraphicsInternal::DeferDelete(Math::Float4 *obj)
{
    deferredDeletes.push_back(obj);
}

// FUNCTION: 0x00529C20
void Eclipse::IGraphicsInternal::FlushDeferredDeletes()
{
    deferredDeletes.DeleteAll(0);
}

// FUNCTION: 0x00529C30 ECBase::ECDynArray<GuiMovieEntry>::~ECDynArray

// FUNCTION: 0x00529C70
bool Eclipse::IGraphicsInternal::StartRenderer(HWND__ *window, unsigned width, unsigned height, bool fullscreen,
                                               bool useHAL, int a6)
{
    GraphicsStructures::CreateManager();
    directDriver = D3DDriver::D3DGraphicsDriverManager::Get()->AcquireGraphicsDriver(
        window, &width, &height, 0, !fullscreen, true, true, useHAL, 1, a6);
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

    renderer = Renderer::CreateRenderer(directDriver, window, ECBase::ECString(L"MainRenderTexture"), width, height, 0,
                                        0x21, 1, 1, 0, false);

    GraphicsStructures::Font *font = renderer->consoleFont;
    GraphicsStructures::InitializePrimitives(directDriver, font, 0xf);
    {
        unsigned clearFlags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
        renderer->SetClearFlags(&clearFlags);
    }

    DisplaySettings settings = directDriver->GetDisplaySettings();
    width = settings.width;
    height = settings.height;

    overlay60 = Renderer::CreateOverlayRenderer(renderer);
    if (!renderer)
        return false;

    SetWindowSize(width, height);
    g_fullscreen = fullscreen;
    isFullScreen = fullscreen;

    if (gameRenderingFlag != 0)
    {
        nullSubmissionQueue = new Renderer::SubmissionQueueNULL();
        scaleformRenderer = new Renderer::ScaleformRenderer();

        if (objD)
            delete objD;
        Graphics::MaterialObjectManager *mom = Graphics::MaterialObjectManager::Get();
        objD = mom->CreateInstance(L"MixGUI");

        if (vignetteMaterial)
            delete vignetteMaterial;
        vignetteMaterial = mom->CreateInstance(L"VignetteGUI");

        BuildMixGuiQuad();
        BuildVignetteMesh();

        if (Multithreading::ThreadManager::Get()->IsMultithreaded())
        {
            renderCommandTask = new Renderer::RenderCommandProcessorTask(threadedDriver);
            Multithreading::ThreadManager::Get()->QueueTask(renderCommandTask, 0);
        }
        else
        {
            renderCommandTask = 0;
        }
    }

    Renderer::SelectDepthPath();
    return true;
}

// FUNCTION: 0x0052A090
void Eclipse::IGraphicsInternal::TickScene(Graphics::ISceneInstance *scene, bool tickFaces, bool stepWorld,
                                           bool frameFirst)
{
    Graphics::ISceneInstance *saved = currentScene;
    currentScene = scene;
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
    currentScene = saved;
}

// FUNCTION: 0x0052A150
void Eclipse::IGraphicsInternal::ResetDevice()
{
    WaitForRenderThread();
    int a = vf40();
    int b = GetFrequency();
    renderThreadDriver->SetDisplayMode(&a, &b, isFullScreen == 0);
    if (scaleformRenderer != 0)
        scaleformRenderer->OnDeviceReset();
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
    deviceReady = true;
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
        Renderer::ScaleformRenderer *s = scaleformRenderer;
        if (s != 0)
            s->OnDeviceReset();
        r = renderer;
        isFullScreen = r->IsFullScreen();
        f_115 = true;
    }
    else if (displayModeChanged == true)
    {
        Renderer::ScaleformRenderer *s = scaleformRenderer;
        displayModeChanged = false;
        if (s != 0)
            s->OnDeviceReset();
        f_115 = true;
    }
    if (deviceReady == false)
    {
        WaitForRenderThread();
        renderer->RecoverDevice();
        Renderer::ScaleformRenderer *s = scaleformRenderer;
        if (s != 0)
            s->OnDeviceReset();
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
        deviceReady = true;
        f_115 = true;
    }
}

// FUNCTION: 0x0052A310
inline GuiMovieEntry::GuiMovieEntry() : layer(-1), safePtr(0)
{
}

// FUNCTION: 0x0052A370
GuiMovieEntry::GuiMovieEntry(GPtr<GFxMovieView> movie, int id,
                             const Multithreading::SynchSafePointer<Graphics::Texture> &reference)
    : first(movie), layer(id), safePtr(reference)
{
}

// FUNCTION: 0x0052A400
GuiMovieEntry::GuiMovieEntry(const GuiMovieEntry &other)
    : first(other.first), layer(other.layer), safePtr(other.safePtr)
{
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
            bool simulationEnabled = currentScene->IsPhysicsSimulationEnabled();
            currentScene->SetPhysicsSimulationEnabled(false);
            currentScene->UpdatePhysics();
            currentScene->SetPhysicsSimulationEnabled(simulationEnabled);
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
    TickScene(currentScene, true, stepWorld, firstScene);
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

// FUNCTION: 0x0052A7B0 std::multiset<GuiMovieEntry>::~multiset

// FUNCTION: 0x0052A8D0 DefaultSet<GuiMovieEntry>::DefaultSet

// FUNCTION: 0x0052A980 DefaultSet<GuiMovieEntry>::~DefaultSet

// FUNCTION: 0x0052AC20
Eclipse::IGraphicsInternal::IGraphicsInternal()
    : objects(0), pillarboxOn(false), mutex18(true, 0), offscreenScenes(0), str74(L"RenderComponent"), event90(0, 0),
      screenshotSequence(), cutsceneRunning(0), applicationTimePaused(0), deviceReady(true), defaultSubmissionQueue(),
      scaleformRenderer(0), guiMovies(GuiMovieEntry()), objD(0), objE(0), vignetteMaterial(0), vignetteMesh(0),
      gameRenderingFlag(0), f_115(false), renderCommandTask(0), vecRange(0), screenshotName(), hideInterface(0),
      nullSubmissionQueue(0), vec15C(0), loadingScreenOn(false), loadingTask(0), deferredDeletes(0)
{
    windowWidth = 0x400;
    windowHeight = 0x300;
    frameSeconds = 0.0f;
    overlay60 = 0;
    currentScene = 0;
    sceneTime = 0.0;
    renderer = 0;
    applicationTime = 0.0;
    directDriver = 0;
    threadedDriver = 0;
    renderThreadDriver = 0;
    submitDriver = 0;
    unk38 = 0;
    isFullScreen = false;
    f_c5 = false;
    useTextureInfix = true;
    characterLightRig = false;
    defaultPoolTextures = 0;
    rendererReloadRequested = false;
    displayModeChanged = false;
    screenshotSequenceFrame = 0;
}

// FUNCTION: 0x0052AE10
inline void Eclipse::IGraphicsInternal::SetApplicationTimePaused(bool paused)
{
    applicationTimePaused = paused;
}

// FUNCTION: 0x0052AE20
inline Renderer::ScaleformRenderer *Eclipse::IGraphicsInternal::GetScaleformRenderer()
{
    return scaleformRenderer;
}

// FUNCTION: 0x0052AE30
inline bool Eclipse::IGraphicsInternal::GetFlag_0xCB()
{
    return deviceReady;
}

// FUNCTION: 0x0052AE40
inline void Eclipse::IGraphicsInternal::SetFlag_0xCB(bool value)
{
    deviceReady = value;
}

// FUNCTION: 0x0052AE50
inline bool Eclipse::IGraphicsInternal::IsGameRenderingEnabled()
{
    return gameRenderingFlag;
}

// FUNCTION: 0x0052AE60
inline Graphics::ISceneInstance *Eclipse::IGraphicsInternal::GetCurrentScene()
{
    return currentScene;
}

// FUNCTION: 0x0052AE70
inline bool Eclipse::IGraphicsInternal::IsFullScreen()
{
    return isFullScreen;
}

// FUNCTION: 0x0052AE80
inline void Eclipse::IGraphicsInternal::AdvanceApplicationTime(float dt)
{
    frameSeconds = dt;
    if (applicationTimePaused == 0)
        applicationTime = applicationTime + dt;
}

// FUNCTION: 0x0052AEA0
inline void Eclipse::IGraphicsInternal::SetSceneTime(double time)
{
    sceneTime = time;
}

// FUNCTION: 0x0052AEB0
inline void Eclipse::IGraphicsInternal::RemoveEndFrameTask(IGameRenderOperation *task)
{
    vecRange.RemoveValue(task);
}

bool Eclipse::IGraphicsInternal::s_worldVisible = true;

inline int Eclipse::IGraphicsInternal::vf40()
{
    return windowWidth;
}

// folded in the exe with Stub::GetDword_0x5C (0x00874E40)
inline Renderer::Renderer *Eclipse::IGraphicsInternal::GetRenderer()
{
    return renderer;
}

// folded in the exe with GraphicsStructures::StreamDataXMLBuilder::GetFrequency (0x00587390)
inline int Eclipse::IGraphicsInternal::GetFrequency()
{
    return windowHeight;
}

// folded in the exe with FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition (0x0084D370)
inline void Eclipse::IGraphicsInternal::SetIgnoreVoicePosition(unsigned char flag)
{
    defaultPoolTextures = flag;
}

// folded in the exe with Stub::DeleteObject (0x00869960)
inline void Eclipse::IGraphicsInternal::vf30(Graphics::ICamera *object)
{
    delete object;
}

// FUNCTION: 0x0052AED0
inline void Eclipse::IGraphicsInternal::AddEndFrameTask(IGameRenderOperation *task)
{
    vecRange.push_back(task);
}

// folded in the exe with D3DDriver::D3DGraphicsDriver::GetResetFailed (0x0086B4C0)
inline bool Eclipse::IGraphicsInternal::GetByte_0x16C()
{
    return loadingScreenOn;
}

// FUNCTION: 0x0052AEF0
inline Eclipse::IGraphicsInternal::~IGraphicsInternal()
{
    FlushDeferredDeletes();
}

// FUNCTION: 0x0052B300 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::insert

// FUNCTION: 0x0052B440 DefaultSet<GuiMovieEntry>::Insert

// FUNCTION: 0x0052B490
inline void Eclipse::IGraphicsInternal::AddGuiMovie(
    GPtr<GFxMovieView> view, int layer, const Multithreading::SynchSafePointer<Graphics::Texture> &renderTarget)
{
    if (view.GetPtr() == 0)
        return;
    if (Multithreading::GetCurrentThreadId() == g_graphicsThreadId)
    {
        bool found;
        // Release the temporary movie reference before testing the lookup result.
        {
            DefaultSet<GuiMovieEntry>::Iterator result = guiMovies.Find(GuiMovieRef(view).movie);
            found = result.second;
        }
        if (!found)
            guiMovies.Insert(GuiMovieEntry(view, layer, renderTarget));
    }
}

// 0x00BF73C0 is ECBase::ECDynArray<GuiMovieEntry>::s_default (a COMDAT static template member,
// so IGraphicsInternal.obj has Pn=0 and emits 0 zero slots in .CRT$XCU); selectany preserves its
// COMDAT linkage while keeping the DAOAddressLibrary name s_nullMixGuiMovie.
// FUNCTION: 0x00ACF540 `dynamic initializer for 'Eclipse::IGraphicsInternal::s_nullMixGuiMovie''
// FUNCTION: 0x00AD5CE0 `dynamic atexit destructor for 'Eclipse::IGraphicsInternal::s_nullMixGuiMovie''
__declspec(selectany) GuiMovieEntry Eclipse::IGraphicsInternal::s_nullMixGuiMovie;

// FUNCTION: 0x0052BB30 ECBase::ECDynArray<GuiMovieEntry>::ECDynArray

static inline GuiMovieEntry &MixGuiMovieAt(ECBase::ECDynArray<GuiMovieEntry> &movies, unsigned int index)
{
    return index < movies.size() ? movies.ElementAt(index) : Eclipse::IGraphicsInternal::s_nullMixGuiMovie;
}

// FUNCTION: 0x0052BBA0
void Eclipse::IGraphicsInternal::MarkMixGuiMoviesDirty()
{
    __pragma(inline_depth(0)) DefaultSet<GuiMovieEntry>::Iterator it;
    __pragma(inline_depth()) ECBase::ECDynArray<GuiMovieEntry> movies(0);
    for (guiMovies.Begin(it); it.second; guiMovies.Next(it))
    {
        const GuiMovieEntry *entry = &CurrentGuiMovie(guiMovies, it);
        if (entry->safePtr.IsValid())
        {
            // The original erases the node at 0x0052BC3F before copying its entry at 0x0052BC49.
            // The copy reads through a dangling pointer. Keep the original call order for the byte match.
            guiMovies.Erase(it);
            movies.push_back(GuiMovieEntry(*entry));
            MixGuiMovieAt(movies, movies.size() - 1).dirty = true;
        }
    }

    unsigned int count = movies.size();
    for (unsigned int i = 0; i < count; ++i)
        guiMovies.Insert(MixGuiMovieAt(movies, i));
}
