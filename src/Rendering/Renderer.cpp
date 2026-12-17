// Original translation unit of Renderer.obj (0x00458E90..0x0045AFC0).

#include "GraphicsStructures/SceneCamera.h"
#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/RenderTargetDepth.h"
#include <limits>
#include <windows.h>
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "General/SafePointer.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/Texture.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "TexManager/TextureManager.h"
#include "Console/Console.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "SpeedTree.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/ShaderParameter.h"
#include "Renderer/ShaderParameterList.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/RenderContext.h"
#include "Renderer/Renderer.h"
#include "Renderer/EclipseUmbraCommander.h"
namespace Graphics
{
class ICamera;
}

namespace Graphics
{
class MaterialPass;
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern Graphics::MaterialPass *g_lastAppliedMaterialPass;
extern unsigned char g_rendererSceneEnabled;
extern float g_creatureShowDistance;
extern unsigned char g_textureManagerCreated;
extern CClientOptions *g_ClientOptions;
extern CClientOptions *g_ClientOptionsDefaults;

// Non-COMDAT .data globals in GOG order (0x00BF22C8..0x00BF22DC)
int g_graphicsDetailLevel = 2;
float g_emitterLodDistance0[3] = {2000.0f, 80.0f, 30.0f};
float g_treeLodFactor = 1.0f;
int g_textureQuality = 1;

// Non-COMDAT .bss globals (VC8 lays out file-scope .bss in reverse order -> GOG 0x00C1EB48..0x00C1EB51)
bool g_useVSync;
bool g_lowEndHardwareMode;
unsigned int g_multisampleLimit;
unsigned int g_multisampleRequest;

namespace
{
float DAT_00c1eb70 = std::numeric_limits<float>::infinity();
double DAT_00c1eb68 = std::numeric_limits<double>::infinity();
} // namespace

// FUNCTION: 0x00ACE680 `dynamic initializer for 'DAT_00c1eb70''
// FUNCTION: 0x00ACE690 `dynamic initializer for 'DAT_00c1eb68''

ECBase::ECString Renderer::Renderer::s_physicsMaterialName(L"Physics.mao");
ECBase::ECString Renderer::Renderer::s_physicsSemanticName(L"Default");

void __cdecl SetTextureQuality(int level);
void __cdecl SetGraphicsDetailLevel(int level);

namespace Renderer
{
class RenderContext;
void SetLowEndHardwareMode(bool lowEnd);
void __cdecl AutoDetectVideoSettings();
void SelectDepthPath();
void ReleaseDriverManagerObject();

namespace ShadowMaps
{
} // namespace ShadowMaps
} // namespace Renderer

static inline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

namespace Renderer
{
// FUNCTION: 0x00458E90
void SetMultisampleRequest(int level)
{
    if (g_multisampleRequest != level)
    {
        g_multisampleRequest = level;
    }
}
} // namespace Renderer

// FUNCTION: 0x00458EB0
void SetGraphicsDetailLevel(int level)
{
    g_graphics->WaitForRenderThread();
    if (g_lowEndHardwareMode)
        level = 0;
    g_graphicsDetailLevel = level;
    float creatureShowDistance;
    switch (level)
    {
    case 0:
        g_emitterLodDistance0[0] = 100.0f;
        g_emitterLodDistance0[1] = 25.0f;
        g_emitterLodDistance0[2] = 5.0f;
        Renderer::ShadowMaps::SetEnabled(0);
        g_treeLodFactor = 0.5f;
        creatureShowDistance = 30.0f;
        break;
    case 1:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 40.0f;
        g_emitterLodDistance0[2] = 15.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.0f;
        creatureShowDistance = 35.0f;
        break;
    case 3:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 80.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.5f;
        creatureShowDistance = 60.0f;
        break;
    default:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 60.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.2f;
        creatureShowDistance = 50.0f;
        break;
    }
    Graphics::MaterialManager::Get()->RebindMaterials();
    Graphics::MaterialObjectManager::Get()->ReloadAll();
    if (g_graphics)
        g_graphics->ApplyLightQuality();
    Renderer::ShadowMaps::SetDetailLevel(level);
    float ambient = 0.0f;
    if (g_graphicsDetailLevel == 0)
        ambient = 0.2f;
    float *color = Renderer::GetViewState()->ambientColor;
    color[0] = ambient;
    color[1] = ambient;
    color[2] = ambient;
    color[3] = 1.0f;
    g_creatureShowDistance = creatureShowDistance;
    if (g_clientExoApp)
        g_clientExoApp->RemakeTreeBounds();
}

// FUNCTION: 0x00459060
void __cdecl SetTextureQuality(int level)
{
    g_graphics->WaitForRenderThread();
    g_textureQuality = level;
    if (g_textureManagerCreated != 0)
    {
        EclipseGame::Get()->SetTextureQuality(level);
        int skip = 2 + ((level != 0) ? -1 : 0);
        TexManager::TextureManager::Get()->SetMipSkip(skip);
        TexManager::TextureManager::Get()->ReloadTextures(false);
    }
}

// FUNCTION: 0x004590B0
void __cdecl Renderer::AutoDetectVideoSettings()
{
    CClientOptions *g = g_ClientOptions;
    bool apply = true;
    if (g != 0)
    {
        if (g->videoSettingsLoaded)
            apply = false;
        bool fx = true;
        unsigned int mem = D3DDriver::D3DGraphicsDriverManager::Get()->GetVideoMemoryMiB();
        int level;
        int detail;
        if (mem > 0x100)
        {
            level = 2;
            detail = (mem > 0x200) + 2;
        }
        else if (mem < 0x100)
        {
            detail = 0;
            level = 0;
            fx = false;
        }
        else
        {
            detail = 1;
            level = 1;
        }
        if (apply)
        {
            SetTextureQuality(level);
            SetGraphicsDetailLevel(detail);
            g_frameEffectsEnabled = fx;
            g->graphicsDetailLevel.Set(detail);
            g->texturePack.Set(level);
            g->enableFrameBufferEffects.Set(fx);
        }
        CClientOptions *d = g_ClientOptionsDefaults;
        d->graphicsDetailLevel.Set(detail);
        d->texturePack.Set(level);
        d->enableFrameBufferEffects.Set(fx);
        d->antialiasingLevel.Set(false);
    }
}

// FUNCTION: 0x004591C0
void Renderer::SetLowEndHardwareMode(bool lowEnd)
{
    CClientOptions *options = g_ClientOptions;
    g_lowEndHardwareMode = lowEnd;
    if (lowEnd)
    {
        SetGraphicsDetailLevel(0);
        if (options != 0)
        {
            options->graphicsDetailLevel.Set(0);
            options->forceLowSettings.Set(true);
            return;
        }
    }
    else if (options != 0)
    {
        options->forceLowSettings.Set(false);
    }
}

// FUNCTION: 0x00459230
void Renderer::SelectDepthPath()
{
    FrameBufferEffect *fx;
    {
        fx = ::Renderer::FindFrameBufferEffect(L"da_depth");
    }
    if (fx == 0)
    {
        {
            QueueFBEffectRequest(fx, L"da_depth", L"da_depth");
        }
        ProcessFBEffectRequests();
        {
            fx = ::Renderer::FindFrameBufferEffect(L"da_depth");
        }
        if (fx == 0)
        {
            return;
        }
    }
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
    Graphics::GraphicsCapabilitiesDriver *caps = dev->GetCapabilities();
    bool cond = (g_ClientOptions != 0) && g_ClientOptions->disableMRT.Get();
    if ((g_multisampleRequest > 0u || cond || caps->aaOverrideEnabled != 0) == true)
    {
        SetDepthPassColorWrite(true);
        fx->SetEnabled(false);
    }
    else
    {
        SetDepthPassColorWrite(false);
        fx->SetEnabled(true);
    }
}

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->DestroyDriver();
}

// FUNCTION: 0x004593D0
void Renderer::Renderer::Destroy(Renderer *obj)
{
    delete obj;
}

// FUNCTION: 0x004593F0
void Renderer::Renderer::SetClearFlags(unsigned int *flags)
{
    clearFlags = *flags;
}

// FUNCTION: 0x00459400
void Renderer::Renderer::RecoverDevice()
{
    device->ResetDevice();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    CreateMainRenderTarget(1);
    if (g_graphics != 0)
    {
        g_graphics->MarkMixGuiMoviesDirty();
    }
}

// FUNCTION: 0x00459440
void Renderer::Renderer::PresentSurface()
{
    if (surface0C != 0)
    {
        Graphics::GetCurrentDriver()->PresentSurface(surface0C);
    }
}

// FUNCTION: 0x00459460
void Renderer::Renderer::PresentSurfaceRect(int a, int b, int c, int d, HWND__ *e)
{
    if (surface0C != 0)
    {
        device->PresentSurfaceRect(surface0C, a, b, c, d, e);
    }
    if (!g_graphics->IsDeviceReady())
    {
        TexManager::TextureManager::Get()->ReloadTextures(true);
        Graphics::MaterialManager::Get()->ReloadShaders();
    }
}

// FUNCTION: 0x004594D0
void Renderer::Renderer::ResetDisplay()
{
    if (GetMoviePlayer() != 0)
    {
        GetMoviePlayer()->SetHidden(true);
    }
    device->ToggleFullscreen();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    CreateMainRenderTarget(2);
    if (g_graphics != 0)
    {
        g_graphics->MarkMixGuiMoviesDirty();
    }
    Graphics::MaterialManager::Get()->ReloadShaders();
    if (GetMoviePlayer() != 0)
    {
        GetMoviePlayer()->OnDeviceReset();
        GetMoviePlayer()->SetHidden(false);
    }
}

// FUNCTION: 0x00459570
bool Renderer::Renderer::AttachWindow(HWND__ *hwnd, int *width, int *height, bool flag)
{
    Graphics::GetSubmitDriver()->DestroySwapChain(surface0C);
    g_graphics->WaitForRenderThread();
    surface0C = 0;
    ShowWindow(hwnd, 1);
    if (ownSwapChain == 0)
    {
        device->SetDisplayMode(width, height, flag);
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (ownSwapChain == 1)
    {
        surface0C = device->CreateSwapChain(hwnd, *width, *height, 1, 1, 0);
    }
    else
    {
        surface0C = device->CreateDefaultSwapChain(0);
    }
    return true;
}

// FUNCTION: 0x00459610
void Renderer::Renderer::AddFrameBufferEffect(FrameBufferEffect *effect)
{
    frameEffects.Add(effect, 1);
}

// FUNCTION: 0x00459630
void Renderer::Renderer::DrawPhysicsDebug()
{
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (mgr->IsDebugVisualizationEnabled())
    {
        ::Renderer::RenderContext *context = ::Renderer::GetViewState();
        Physics::DebugLineBatch::Get()->Draw(physicsDebugMaterial, context);
    }
}

// FUNCTION: 0x00459660
Renderer::ICameraInternal *__cdecl Renderer::ResolveCamera(Graphics::ICamera *node)
{
    Graphics::ICamera *n = node;
    ICameraInternal *result = 0;
    if (n != 0)
    {
        if (n->GetCameraType() != 0 && n->GetCameraType() != 1)
        {
            if (n->GetCameraType() == 2)
            {
                result = static_cast<GraphicsStructures::SceneCamera *>(n)->innerCamera;
            }
        }
        else
        {
            result = static_cast<ICameraInternal *>(n);
        }
    }
    return result;
}

// FUNCTION: 0x004597B0
void Renderer::Renderer::SetClearColor(const ClearColor &rgba)
{
    clearColor = rgba;
}

// FUNCTION: 0x004597D0
void Renderer::Renderer::ApplyCamera(Graphics::ICamera *camera, RenderContext *context)
{
    ICameraInternal *cam = static_cast<ICameraInternal *>(camera);
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(cam);

    context->projection = cam->GetProjectionMatrix();
    context->SetViewMatrix(cam->GetViewMatrix());
    context->SetCameraPositionW(cam->GetFloat138());
}

// FUNCTION: 0x00459860
void Renderer::Renderer::CollectResourceFootprint(Graphics::MemoryFootprintTally *arg)
{
    if (synch14.target != 0)
    {
        synch14.Get()->CollectResourceFootprint(arg);
    }
    if (synch20.target != 0)
    {
        synch20.Get()->CollectResourceFootprint(arg);
    }
}

// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (clearFlags != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        drv = Graphics::GetCurrentDriver();
        drv->Clear(clearFlags);
    }
}

// FUNCTION: 0x004598F0
void Renderer::Renderer::EndRender(Graphics::ICamera *camera)
{
    if (camera != 0)
    {
        g_currentFrameBufferEffects = savedFrameEffects;
        if (drawPhysicsDebug != 0)
        {
            Graphics::ICamera *resolved = ResolveCamera(camera);
            ApplyCamera(resolved, GetViewState());
            DrawPhysicsDebug();
        }
    }
    if (r10 != 0)
    {
        r10->MarkUnbound();
        if (r10 != 0)
        {
            r10->vf18();
        }
    }
    g_lastAppliedMaterialPass = 0;
}

// FUNCTION: 0x00459B00
void Renderer::Renderer::BeginRender(Graphics::ICamera *camera)
{
    Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
    g_rendererSceneEnabled = sceneRenderingEnabled;
    Graphics::ICamera *cam = ResolveCamera(camera);
    if (surface0C != 0)
    {
        drv->BindSwapSurface(surface0C);
    }
    else
    {
        drv->SetRenderTargetTexture(r10, 0, true, true);
    }
    if (camera != 0)
    {
        ApplyCamera(cam, GetViewState());
        savedFrameEffects = g_currentFrameBufferEffects;
        if (frameEffects.effects.InlineSize() > 0)
        {
            g_currentFrameBufferEffects = &frameEffects;
        }
    }
}

// FUNCTION: 0x00459B90
void Renderer::Renderer::RenderMovieFrame()
{
    if (moviePlayer78 != 0)
    {
        moviePlayer78->Update(false);
        BeginRender(0);
        moviePlayer78->Draw();
        EndRender(0);
    }
}

// FUNCTION: 0x00459D90
void Renderer::Renderer::RemoveFrameBufferEffect(FrameBufferEffect *effect)
{
    FrameBufferEffect *value = effect;
    frameEffects.effects.RemoveValue(value);
}

// FUNCTION: 0x00459DB0 std::vector<Renderer::ShaderParameter>::erase

// FUNCTION: 0x00459E20 std::vector<Renderer::ShaderParameter>::_Tidy

// FUNCTION: 0x00459E70
Renderer::ShaderParameterList::~ShaderParameterList()
{
}

// FUNCTION: 0x0045A2D0 std::vector<Renderer::ShaderParameter>::resize

// FUNCTION: 0x0045A3B0
Renderer::ShaderParameterList::ShaderParameterList(unsigned int count)
{
    if (count > 0)
    {
        resize(count);
    }
}

// FUNCTION: 0x0045A410
void Renderer::ShaderParameterList::Clear(bool releaseMemory)
{
    if (releaseMemory)
    {
        erase(begin(), end());
        std::vector<ShaderParameter>().swap(*this);
    }
    else
    {
        if (!empty())
        {
            resize(0);
        }
    }
}

// FUNCTION: 0x0045A4F0
void Renderer::Renderer::QueueScreenshot(const ShaderParameter &param)
{
    vec2C.push_back(param);
}

namespace Renderer
{
static inline const ShaderParameter &ScreenshotAt(const ShaderParameterList &queue, unsigned index)
{
    if (index < queue.size())
        return queue[index];
    return VectorAtOrEmpty<ShaderParameter>::s_default;
}

// FUNCTION: 0x0045A500
void Renderer::SaveQueuedScreenshots()
{
    for (unsigned i = 0; i < vec2C.size(); ++i)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
        if (GetRenderTarget())
        {
            driver->SaveToFileOther(GetRenderTarget(), ScreenshotAt(vec2C, i).name.c_str(),
                                    ScreenshotAt(vec2C, i).imageFormat, ScreenshotAt(vec2C, i).crop,
                                    ScreenshotAt(vec2C, i).imageInfo);
        }
        else
        {
            driver->SaveToFile(GetSwapChain(), ScreenshotAt(vec2C, i).name, ScreenshotAt(vec2C, i).imageFormat,
                               ScreenshotAt(vec2C, i).captureMode, ScreenshotAt(vec2C, i).crop,
                               ScreenshotAt(vec2C, i).imageInfo, ScreenshotAt(vec2C, i).saveAsynchronously);
        }
    }
    vec2C.Clear(false);
}
} // namespace Renderer

// FUNCTION: 0x0045A7E0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, HWND__ *window, int width, int height,
                             unsigned char drawPhysicsDebug, unsigned char createSwapChain, unsigned char clearDepth,
                             unsigned char clearStencil, bool copyBackBuffer)
    : device(dev), synch14(0), synch20(0), physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag41(1), flag44(1),
      drawPhysicsDebug(drawPhysicsDebug), ownSwapChain(createSwapChain),
      frameEffects((InitializeClearColor(clearColor), 3)), savedFrameEffects(0), moviePlayer78(0),
      sceneRenderingEnabled(1)
{
    driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
    if (driverManager != 0 && device != 0)
    {
        if (ownSwapChain == 1)
        {
            surface0C = device->CreateSwapChain(window, width, height, true, 1, copyBackBuffer);
        }
        else
        {
            surface0C = device->CreateDefaultSwapChain(copyBackBuffer);
        }
        clearFlags = D3DCLEAR_TARGET;
        if (clearDepth != 0)
        {
            clearFlags = D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER;
            device->SetClearDepth(1.0f);
        }
        if (clearStencil != 0)
        {
            clearFlags |= D3DCLEAR_STENCIL;
            device->SetClearStencil(0x7f);
        }
        synch14 = 0;
        r10 = 0;
        synch20 = 0;
        unk1C = 0;
        valid = true;
        if (device != 0 && drawPhysicsDebug == 1)
        {
            Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
            delete physicsDebugMaterial;
            physicsDebugMaterial = manager->CreateInstance(s_physicsMaterialName);
            if (physicsDebugMaterial != 0)
            {
                physicsDebugMaterial->SelectSemantic(&s_physicsSemanticName);
            }
            moviePlayer78 = new MoviePlayerInternal(device);
        }
    }
}

// FUNCTION: 0x0045A9C0
inline bool Renderer::Renderer::IsValid()
{
    return valid;
}

static inline bool IsDisplaySettingsFullScreen(const DisplaySettings &s)
{
    return s.windowed == false;
}

// FUNCTION: 0x0045A9D0
inline bool Renderer::Renderer::IsFullScreen()
{
    return IsDisplaySettingsFullScreen(device->GetDisplaySettings());
}

// FUNCTION: 0x0045A9F0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, Multithreading::SynchSafePointer<Graphics::Texture> target)
    : driverManager(0), device(dev), surface0C(0), r10(0), synch14(target), unk1C(0), synch20(0),
      physicsDebugMaterial(0), vec2C(0), consoleFont(0), valid(false), flag41(1), flag42(0), flag43(0), flag44(1),
      drawPhysicsDebug(0), ownSwapChain(0), clearFlags(D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER), unk4C(0),
      frameEffects((InitializeClearColor(clearColor), 3)), moviePlayer78(0), sceneRenderingEnabled(1)
{
    r10 = device->CreateTextureRenderTarget(synch14.Get()->GetNativeTexture(), Graphics::RenderTargetDepthOwn,
                                            Graphics::FormatD24S8);
    device->SetClearDepth(1.0f);
    valid = true;
}

// FUNCTION: 0x0045AB20
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev)
    : driverManager(0), device(dev), synch14(0), unk1C(0), synch20(0), physicsDebugMaterial(0), vec2C(0),
      consoleFont(0), valid(true), flag41(0), flag42(1), flag43(1), flag44(0), drawPhysicsDebug(0),
      frameEffects((InitializeClearColor(clearColor), 3))
{
    moviePlayer78 = 0;
    sceneRenderingEnabled = 1;
    clearFlags = D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL;
    r10 = device->CreateBackBufferRenderTarget(0, 0);
    surface0C = device->CreateDefaultSwapChain(false);
    consoleFont = new GraphicsStructures::Font(device, r10->GetHeight(), r10->GetWidth());
    Console::Console::Get()->SetFont(consoleFont);
}

// FUNCTION: 0x0045AC70
inline Renderer::Renderer::~Renderer()
{
    if (moviePlayer78 != 0)
    {
        delete moviePlayer78;
        moviePlayer78 = 0;
    }
    delete physicsDebugMaterial;
    physicsDebugMaterial = 0;
    if (surface0C != 0)
    {
        Graphics::GetSubmitDriver()->DestroySwapChain(surface0C);
    }
    Graphics::GetSubmitDriver()->DestroyRenderTarget(r10);
    Graphics::GetSubmitDriver()->DestroyRenderTarget(unk1C);
    r10 = 0;
    synch14 = 0;
    unk1C = 0;
    synch20 = 0;
    delete consoleFont;
    device = 0;
}

// FUNCTION: 0x0045AD90
inline Multithreading::SynchSafePointer<Graphics::Texture> Renderer::Renderer::GetTargetTexture()
{
    return synch14;
}

namespace Renderer
{
// FUNCTION: 0x0045ADB0
Renderer *__cdecl CreateRenderer(Graphics::GraphicsDriver *driver, HWND__ *window, const ECBase::ECString &name,
                                 int width, int height, int unused1, int unused2, int depth, int stencil, int offscreen,
                                 bool flags)
{
    Renderer *renderer = new Renderer(driver, window, width, height, 1, offscreen, depth, stencil, flags);
    if (!renderer->IsValid())
    {
        delete renderer;
        return 0;
    }
    return renderer;
}
} // namespace Renderer

// FUNCTION: 0x0045AE70
::Renderer::Renderer *__cdecl Renderer::Renderer::CreateForTexture(
    Graphics::GraphicsDriver *device, const Multithreading::SynchSafePointer<Graphics::Texture> &smartPtr)
{
    ::Renderer::Renderer *r = new ::Renderer::Renderer(device, smartPtr);
    if (!r->IsValid())
    {
        delete r;
        return 0;
    }
    return r;
}

namespace Renderer
{
// FUNCTION: 0x0045AF20
Renderer *__cdecl CreateOverlayRenderer(Renderer *mainRenderer)
{
    Renderer *renderer = new Renderer(mainRenderer->device);
    if (!renderer->IsValid())
    {
        delete renderer;
        return 0;
    }
    return renderer;
}
} // namespace Renderer

// folded in the exe with Stub::NoOp_4 (0x00455850)
void Renderer::Renderer::vf08(int)
{
}

// folded in the exe with Stub::GetDword_0x8
Graphics::GraphicsDriver *Renderer::Renderer::GetGraphicsDriver()
{
    return device;
}

// folded in the exe with Stub::GetDword_0x10 (0x0041F050)
Graphics::RenderTarget *Renderer::Renderer::GetRenderTarget()
{
    return r10;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
Graphics::SwapChain *Renderer::Renderer::GetSwapChain()
{
    return surface0C;
}

// folded in the exe with D3DDriver::D3DBatchIndex::GetVertexCount (0x00870880)
Renderer::MoviePlayerInternal *Renderer::Renderer::GetMoviePlayer()
{
    return moviePlayer78;
}

// MoviePlayerInternal expands the hash reset in ClearPreloaded. The preload
// table destructor and range erase use the normal out-of-line STL calls.
typedef ECBase::ECHashMap<ECBase::ECString, BINK *>::Base PreloadedMap;
template ECBase::ECHashMap<ECBase::ECString, BINK *>::~ECHashMap();
template PreloadedMap::iterator PreloadedMap::_Mybase::erase(PreloadedMap::iterator, PreloadedMap::iterator);
