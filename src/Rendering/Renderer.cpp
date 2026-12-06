// Original translation unit of Renderer.obj (0x00458E90..0x0045AFC0).

#include "PCH/GraphicsPCH.h"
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
#include "MaterialObjectRef.h"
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
bool g_lowEndHardwareMode;
unsigned int g_multisampleLimit;
unsigned int g_multisampleRequest;

void __cdecl SetTextureQuality(int level);
void __cdecl SetGraphicsDetailLevel(int level);

namespace Renderer
{
void *__cdecl GetViewState();
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);
void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);
void __cdecl ProcessFBEffectRequests();
void __cdecl SetDepthPassColorWrite(unsigned char enable);
void SetLowEndHardwareMode(bool lowEnd);
void __cdecl AutoDetectVideoSettings();
void SelectDepthPath();
void ReleaseDriverManagerObject();
void *ResolveCamera(void *node);

namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);
void SetDetailLevel(int level);
} // namespace ShadowMaps
} // namespace Renderer

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

static inline void CopyShaderRect(Graphics::Rect &dst, const Graphics::Rect &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.width = src.width;
    dst.height = src.height;
}

// Matches std::_Copy_opt<Renderer::ShaderParameter *> at 0x004596B0 (115B):
// inlining Rect assignment splits the induction variables at +0x24.
template <>
inline __declspec(noinline) Renderer::ShaderParameter
    *__cdecl std::_Copy_opt<Renderer::ShaderParameter *, Renderer::ShaderParameter *, std::forward_iterator_tag>(
        Renderer::ShaderParameter *_First, Renderer::ShaderParameter *_Last, Renderer::ShaderParameter *_Dest,
        std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    int Renderer::ShaderParameter::*const lastField = &Renderer::ShaderParameter::unk3C;
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->name = _First->name;
        CopyShaderRect(_Dest->crop, _First->crop);
        _Dest->imageFormat = _First->imageFormat;
        _Dest->captureMode = _First->captureMode;
        _Dest->imageInfo = _First->imageInfo;
        _Dest->saveAsynchronously = _First->saveAsynchronously;
        _Dest->*lastField = _First->*lastField;
    }
    return _Dest;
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
    float uVar1;
    switch (level)
    {
    case 0:
        g_emitterLodDistance0[0] = 100.0f;
        g_emitterLodDistance0[1] = 25.0f;
        g_emitterLodDistance0[2] = 5.0f;
        Renderer::ShadowMaps::SetEnabled(0);
        g_treeLodFactor = 0.5f;
        uVar1 = 30.0f;
        break;
    case 1:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 40.0f;
        g_emitterLodDistance0[2] = 15.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.0f;
        uVar1 = 35.0f;
        break;
    case 3:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 80.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.5f;
        uVar1 = 60.0f;
        break;
    default:
        g_emitterLodDistance0[0] = 1000.0f;
        g_emitterLodDistance0[1] = 60.0f;
        g_emitterLodDistance0[2] = 30.0f;
        Renderer::ShadowMaps::SetEnabled(1);
        g_treeLodFactor = 1.2f;
        uVar1 = 50.0f;
        break;
    }
    Graphics::MaterialManager::Get()->RebindMaterials();
    Graphics::MaterialObjectManager::Get()->ReloadAll();
    if (g_graphics)
        g_graphics->ApplyLightQuality();
    Renderer::ShadowMaps::SetDetailLevel(level);
    float s = 0.0f;
    if (g_graphicsDetailLevel == 0)
        s = 0.2f;
    float *vs = (float *)((char *)Renderer::GetViewState() + 0xc0);
    vs[0] = s;
    vs[1] = s;
    vs[2] = s;
    vs[3] = 1.0f;
    g_creatureShowDistance = uVar1;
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
        unsigned int mem = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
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

static __forceinline Renderer::FrameBufferEffect *FindEffectByName(const ECBase::ECString &name)
{
    return Renderer::FindFrameBufferEffect(const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x00459230
void Renderer::SelectDepthPath()
{
    FrameBufferEffect *fx;
    {
        fx = FindEffectByName(L"da_depth");
    }
    if (fx == 0)
    {
        {
            QueueFBEffectRequest(static_cast<FrameBufferEffect *>(fx), L"da_depth", L"da_depth");
        }
        ProcessFBEffectRequests();
        {
            fx = FindEffectByName(L"da_depth");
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
        SetDepthPassColorWrite(1);
        fx->SetEnabled(false);
    }
    else
    {
        SetDepthPassColorWrite(0);
        fx->SetEnabled(true);
    }
}

// FUNCTION: 0x004593C0
void Renderer::ReleaseDriverManagerObject()
{
    D3DDriver::D3DGraphicsDriverManager::Get()->DestroyDriver();
}

// FUNCTION: 0x004593D0
void Renderer::Renderer::Destroy(void *obj)
{
    delete static_cast<Renderer *>(obj);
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
        static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->PresentSurface(surface0C);
    }
}

// FUNCTION: 0x00459460
void Renderer::Renderer::PresentSurfaceRect(int a, int b, int c, int d, int e)
{
    if (surface0C != 0)
    {
        device->PresentSurfaceRect(surface0C, a, b, c, d, e);
    }
    if (!g_graphics->GetFlag_0xCB())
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
bool Renderer::Renderer::AttachWindow(void *hwnd, int *width, int *height, int flag)
{
    Graphics::GetSubmitDriver()->DestroySwapChain((Graphics::SwapChain *)surface0C);
    g_graphics->WaitForRenderThread();
    surface0C = 0;
    ShowWindow((HWND)hwnd, 1);
    if (flag46 == 0)
    {
        device->SetDisplayMode(width, height, *reinterpret_cast<bool *>(&flag));
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (flag46 == 1)
    {
        surface0C = device->CreateSwapChain((HWND__ *)hwnd, *width, *height, 1, 1, 0);
    }
    else
    {
        surface0C = device->CreateDefaultSwapChain(0);
    }
    return true;
}

// FUNCTION: 0x00459610
void Renderer::Renderer::AddFrameBufferEffect(void *effect)
{
    frameEffects.Add(effect, 1);
}

// FUNCTION: 0x00459630
void Renderer::Renderer::DrawPhysicsDebug()
{
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (mgr->IsDebugVisualizationEnabled())
    {
        void *context = ::Renderer::GetViewState();
        Physics::DebugLineBatch::Get()->Draw(physicsDebugMaterial, context);
    }
}

class SceneNode
{
  public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual int GetNodeKind();
    void *camera; // 0x04
};

// FUNCTION: 0x00459660
void *__cdecl Renderer::ResolveCamera(void *node)
{
    SceneNode *n = (SceneNode *)node;
    void *result = 0;
    if (n != 0)
    {
        if (n->GetNodeKind() != 0 && n->GetNodeKind() != 1)
        {
            if (n->GetNodeKind() == 2)
            {
                result = n->camera;
            }
        }
        else
        {
            result = n;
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
void Renderer::Renderer::ApplyCamera(void *camera, void *viewState)
{
    ICameraInternal *cam = static_cast<ICameraInternal *>(camera);
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(cam);

    RenderContext *context = static_cast<RenderContext *>(viewState);
    {
        *reinterpret_cast<Math::Matrix4x4f *>(context->projection) = cam->GetProjectionMatrix();
    }
    {
        Math::Matrix4x4f buffer;
        context->SetViewMatrix(cam->GetViewMatrix(buffer.m));
    }
    static_cast<ICameraInternal *>(viewState)->ICameraInternal::SetFloat13C(cam->GetFloat138());
}

// FUNCTION: 0x00459860
void Renderer::Renderer::CollectResourceFootprint(int arg)
{
    if (synch14.IsValid())
    {
        static_cast<Graphics::Texture *>(synch14.Get())->CollectResourceFootprint(arg);
    }
    if (synch20.IsValid())
    {
        static_cast<Graphics::Texture *>(synch20.Get())->CollectResourceFootprint(arg);
    }
}

// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (clearFlags != 0)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        drv->Clear(clearFlags);
    }
}

// FUNCTION: 0x004598F0
void Renderer::Renderer::EndRender(void *camera)
{
    if (camera != 0)
    {
        g_currentFrameBufferEffects = savedFrameEffects;
        if (flag45 != 0)
        {
            void *resolved = ResolveCamera(camera);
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
void Renderer::Renderer::BeginRender(void *camera)
{
    Graphics::GraphicsDriver *drv = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
    g_rendererSceneEnabled = flag7C;
    void *cam = ResolveCamera(camera);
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
        FrameBufferEffects *fe = &frameEffects;
        unsigned count = fe->effects.RawLast() - fe->effects.RawFirst();
        if (fe->effects.RawFirst() != 0 && count > 0)
        {
            g_currentFrameBufferEffects = fe;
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
void Renderer::Renderer::RemoveFrameBufferEffect(void *effect)
{
    FrameBufferEffect *value = static_cast<FrameBufferEffect *>(effect);
    frameEffects.effects.RemoveValue(value);
}

// FUNCTION: 0x00459DB0 std::vector<Renderer::ShaderParameter>::erase

// FUNCTION: 0x00459E20 std::vector<Renderer::ShaderParameter>::_Tidy
template __declspec(noinline) void std::vector<Renderer::ShaderParameter>::_Tidy();

// FUNCTION: 0x00459E70 std::vector<Renderer::ShaderParameter>::~vector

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
static __forceinline const ShaderParameter &ScreenshotAt(const ShaderParameterList &queue, unsigned index)
{
    if (index < queue.size())
        return queue[index];
    return VectorAtOrEmpty<ShaderParameter>::s_default;
}

static __forceinline void SaveRenderTarget(Renderer *renderer, Graphics::GraphicsDriver *driver, unsigned i,
                                           const ECBase::ECString &name)
{
    driver->SaveToFileOther(renderer->GetRenderTarget(), name, ScreenshotAt(renderer->vec2C, i).imageFormat,
                            ScreenshotAt(renderer->vec2C, i).crop, ScreenshotAt(renderer->vec2C, i).imageInfo);
}

// FUNCTION: 0x0045A500
void Renderer::SaveQueuedScreenshots()
{
    for (unsigned i = 0; i < vec2C.size(); ++i)
    {
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
        if (GetRenderTarget())
        {
            SaveRenderTarget(this, driver, i, ScreenshotAt(vec2C, i).name.c_str());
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
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, int a2, int a3, int a4, unsigned char a5, unsigned char a6,
                             unsigned char a7, unsigned char a8, bool a9)
    : device(dev), synch14(0), synch20(0), physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag41(1), flag44(1),
      flag45(a5), flag46(a6), frameEffects((InitializeClearColor(clearColor), 3)), savedFrameEffects(0),
      moviePlayer78(0), flag7C(1)
{
    driverManager = D3DDriver::D3DGraphicsDriverManager::Get();
    if (driverManager != 0 && device != 0)
    {
        if (flag46 == 1)
        {
            surface0C = device->CreateSwapChain(reinterpret_cast<HWND>(a2), a3, a4, true, 1, a9);
        }
        else
        {
            surface0C = device->CreateDefaultSwapChain(a9);
        }
        clearFlags = 1;
        if (a7 != 0)
        {
            clearFlags = 3;
            device->SetClearDepth(1.0f);
        }
        if (a8 != 0)
        {
            clearFlags |= 4;
            device->SetClearStencil(0x7f);
        }
        synch14 = static_cast<void *>(0);
        r10 = 0;
        synch20 = static_cast<void *>(0);
        unk1C = 0;
        flag40 = true;
        if (device != 0 && a5 == 1)
        {
            Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
            delete physicsDebugMaterial;
            physicsDebugMaterial =
                static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(&s_physicsMaterialName));
            if (physicsDebugMaterial != 0)
            {
                reinterpret_cast<MaterialObjectRef *>(physicsDebugMaterial)->SelectSemantic(&s_physicsSemanticName);
            }
            moviePlayer78 = new MoviePlayerInternal(device);
        }
    }
}

// FUNCTION: 0x0045A9C0
bool Renderer::Renderer::IsValid()
{
    return flag40;
}

static __forceinline bool IsDisplaySettingsFullScreen(const DisplaySettings &s)
{
    return s.windowed == false;
}

// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    return IsDisplaySettingsFullScreen(device->GetDisplaySettings());
}

// FUNCTION: 0x0045A9F0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver *dev, Multithreading::SynchSafePointer<void> target)
    : driverManager(0), device(dev), surface0C(0), r10(0), synch14(target), unk1C(0), synch20(0),
      physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag40(false), flag41(1), flag42(0), flag43(0), flag44(1),
      flag45(0), flag46(0), clearFlags(3), unk4C(0), frameEffects((InitializeClearColor(clearColor), 3)),
      moviePlayer78(0), flag7C(1)
{
    r10 =
        device->CreateTextureRenderTarget(static_cast<Graphics::Texture *>(synch14.Get())->GetNativeTexture(), 2, 0x1c);
    device->SetClearDepth(1.0f);
    flag40 = true;
}

// FUNCTION: 0x0045AB20
Renderer::Renderer::Renderer(void *dev)
    : driverManager(0), device(static_cast<Graphics::GraphicsDriver *>(dev)), synch14(0), unk1C(0), synch20(0),
      physicsDebugMaterial(0), vec2C(0), consoleFont(0), flag40(true), flag41(0), flag42(1), flag43(1), flag44(0),
      flag45(0), frameEffects((InitializeClearColor(clearColor), 3))
{
    moviePlayer78 = 0;
    flag7C = 1;
    clearFlags = 6;
    r10 = device->CreateBackBufferRenderTarget(0, 0);
    surface0C = device->CreateDefaultSwapChain(false);
    consoleFont = new GraphicsStructures::Font(device, r10->GetHeight(), r10->GetWidth());
    static_cast<Console::Console *>(Console::Console::Get())->SetFont(consoleFont);
}

// FUNCTION: 0x0045AC70
Renderer::Renderer::~Renderer()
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
    synch14 = static_cast<void *>(0);
    unk1C = 0;
    synch20 = static_cast<void *>(0);
    delete consoleFont;
    device = 0;
}

// FUNCTION: 0x0045AD90
void *Renderer::Renderer::GetTargetTexture(void *out)
{
    volatile int dummy = 0;
    Multithreading::SynchSafePointer<void> *p = (Multithreading::SynchSafePointer<void> *)out;
    p->CopyFrom(synch14);
    return out;
}

namespace Renderer
{
// FUNCTION: 0x0045ADB0
Renderer *__cdecl CreateRenderer(Graphics::GraphicsDriver *driver, void *window, void *name, int width, int height,
                                 int unused1, int unused2, int depth, int stencil, int offscreen, bool flags)
{
    Renderer *renderer =
        new Renderer(driver, reinterpret_cast<int>(window), width, height, 1, offscreen, depth, stencil, flags);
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
    Graphics::GraphicsDriver *device, const Multithreading::SynchSafePointer<void> &smartPtr)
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
