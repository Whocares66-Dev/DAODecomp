#include "Multithreading/Mutex.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "FixedArray.h"
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Console/Console.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Renderer/Renderer.h"
#include "TexManager/TextureManager.h"
#include "EclipseGame.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/RenderContext.h"
#include "SpeedTree.h"
#include "Renderer/ShaderParameter.h"
#include "Graphics/MaterialManager.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "CClientOptions.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#undef FindResource

namespace SpeedTree
{
void SetCameraAndLodFactor(Renderer::ICameraInternal *camera);
}

template <> std::vector<Renderer::ShaderParameter>::vector(size_type);
template <> std::vector<Renderer::ShaderParameter>::~vector();

namespace Renderer
{
void ReleaseRenderTargets(unsigned char release);
ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames(0);
bool IsFBEffectFileLoaded(ECBase::ECString *name);
void *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);
class ObjectNodeLightReference;
void *__cdecl GetViewState();
} // namespace Renderer

namespace Graphics
{
void *GetDirectDriver();
class MaterialPass;
} // namespace Graphics
extern Graphics::MaterialPass *g_lastAppliedMaterialPass;
unsigned char g_rendererSceneEnabled = 1;

namespace Graphics
{
}

extern unsigned int g_multisampleRequest;
extern unsigned int g_multisampleLimit;

static __forceinline Graphics::RenderTarget **BoundSlot(unsigned i)
{
    if (!(i < Renderer::s_boundTargets.Size()))
    {
        return &FixedArray<Graphics::RenderTarget *>::s_default;
    }
    return reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.Data()) + i;
}

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

// FUNCTION: 0x00455EC0
void __cdecl Renderer::ReleaseRenderTargets(unsigned char release)
{
    g_renderTargetMutex.Lock(-1);
    unsigned i = 0;
    do
    {
        if (*BoundSlot(i) != 0 && release != 0)
        {
            (*BoundSlot(i))->MarkUnbound();
        }
        Graphics::RenderTarget **p = BoundSlot(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}

// FUNCTION: 0x00456280
bool Renderer::IsFBEffectFileLoaded(ECBase::ECString *name)
{
    unsigned i = 0;
    bool found = false;
    unsigned count = s_loadedFBEffectFileNames.InlineSize();
    while (!found)
    {
        ECBase::ECString *begin = s_loadedFBEffectFileNames.RawFirst();
        ECBase::ECString *end = s_loadedFBEffectFileNames.RawLast();
        if (i >= count)
            break;
        ECBase::ECString *other;
        if (begin == 0 || i >= (unsigned)(end - begin))
            other = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        else
            other = begin + i;
        if (name->EqualsNoCase(other))
            found = true;
        ++i;
    }
    return found;
}

// FUNCTION: 0x004569F0
void __cdecl Renderer::Renderer::CreateMainRenderTarget(unsigned int size)
{
    Graphics::GetSubmitDriver()->DestroyRenderTarget(g_mainRenderTarget);
    Graphics::RenderTarget *t = FrameBufferEffects::s_driver->CreateBackBufferRenderTarget(0, (size << 16) | 2);
    g_mainRenderTarget = t;
    if (t != 0)
    {
        t->widthScale = 1.0f;
        ((Graphics::RenderTarget *volatile &)g_mainRenderTarget)->heightScale = 1.0f;
        ReleaseRenderTargets(0);
        FrameBufferEffects::OnResize(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                                     g_mainRenderTarget->GetWidth(), g_mainRenderTarget->GetHeight(), 1);
    }
}

extern CClientOptions *g_ClientOptions;
extern bool g_lowEndHardwareMode;
void SetGraphicsDetailLevel(int level);

// FUNCTION: 0x00457DF0
Renderer::FrameBufferEffect *Renderer::LoadFBEffectFromGFF(void *gffStruct)
{
    Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(gffStruct);
    FrameBufferEffect *effect = 0;
    unsigned int index = 0;
    unsigned int noString;
    unsigned int typeWord;
    unsigned int type;
    Gff4::TemplateView fileNameView;

    Gff4::Field *fileNameField = reader->GetTemplateView(&fileNameView)->FindFieldById(0x1590);
    const wchar_t *fileNameText = static_cast<const wchar_t *>(reader->ReadStringPtr(fileNameField, &index));
    ECBase::ECString fileName(fileNameText);
    index = 0;
    Gff4::Field *effectNameField;
    {
        Gff4::TemplateView view;
        effectNameField = reader->GetTemplateView(&view)->FindFieldById(0x1591);
    }
    const wchar_t *effectNameText = static_cast<const wchar_t *>(reader->ReadStringPtr(effectNameField, &index));
    ECBase::ECString effectName(effectNameText);

    if (fileName.size() != 0 && effectName.size() != 0)
    {
        ECBase::ECDynArray<FrameBufferEffect *> effects(0);
        if (LoadFrameBufferEffects(fileName, &effects) != 0)
        {
            unsigned int count = effects.InlineSize();
            unsigned int i = 0;
            if (count > 0)
            {
                for (; i < count; ++i)
                {
                    if (effectName.EqualsNoCase(&effects[i]->GetName()) == true)
                    {
                        effect = effects[i];
                        effects.RemoveAt(i);
                        break;
                    }
                }
            }
            effects.DeleteAll(false);
            if (effect != 0)
            {
                ECBase::ECString resourceName;
                union {
                    Gff4::TemplateView listView;
                    Gff4::ValueRef value;
                };
                Gff4::Field *field = reader->GetTemplateView(&listView)->FindFieldById(0x1592);
                Gff4::ListReader list;
                reader->ReadList(&list, field);
                unsigned int elementCount = list.first != 0 ? *list.first : 0;
                index = 0;
                if (elementCount > 0)
                {
                    noString = 0;
                    do
                    {
                        Gff4::StructReader element = list.GetStructElement(index);
                        Gff4::TemplateView nameView;
                        field = element.GetTemplateView(&nameView)->FindFieldById(0x1593);
                        const wchar_t *name = static_cast<const wchar_t *>(element.ReadStringPtr(field, &noString));
                        resourceName.Assign(name);
                        FrameBufferResource *resource = effect->FindResource(&resourceName);
                        if (resource != 0)
                        {
                            Gff4::TemplateView valueView;
                            field = element.GetTemplateView(&valueView)->FindFieldById(0x1594);
                            type = *element.GetFieldTypeWord(&typeWord, field);
                            unsigned int raw = element.GetFieldRawDword(field);
                            Gff4::ImageHeader *image = element.image;
                            unsigned int imageSize = element.imageSize;
                            value.offset = raw;
                            int kind = resource->kind;
                            value.block = reinterpret_cast<Gff4::ValueBlock *>(image);
                            value.unk4 = imageSize;
                            value.type = type;
                            switch (kind)
                            {
                            case 3:
                                static_cast<FBFloat32Resource *>(resource)->SetValue(value.ReadFloat());
                                break;
                            case 4: {
                                Math::VectorUA4f v(reinterpret_cast<const Math::VectorUA4f &>(value.ReadVector4()));
                                reinterpret_cast<Math::VectorUA4f *>(
                                    static_cast<FBVector4fResource *>(resource)->vecRaw)
                                    ->Math::VectorUA4f::VectorUA4f(&v);
                                break;
                            }
                            }
                        }
                        ++index;
                    } while (index < elementCount);
                }
            }
        }
    }
    return effect;
}

namespace Renderer
{
void SetLowEndHardwareMode(bool lowEnd);
}

unsigned char g_textureManagerCreated;
int g_textureQuality = 1;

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

namespace Renderer
{
FrameBufferEffect *FindFrameBufferEffect(const ECBase::ECString &name);
void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);
void ProcessFBEffectRequests();
void SetDepthPassColorWrite(unsigned char enable);
void SelectDepthPath();
} // namespace Renderer

// FUNCTION: 0x00459230
void Renderer::SelectDepthPath()
{
    FrameBufferEffect *fx;
    {
        fx = FindFrameBufferEffect(L"da_depth");
    }
    if (fx == 0)
    {
        {
            QueueFBEffectRequest(fx, L"da_depth", L"da_depth");
        }
        ProcessFBEffectRequests();
        {
            fx = FindFrameBufferEffect(L"da_depth");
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
    if ((g_multisampleRequest > 0u || cond || caps->unk14 != 0) == true)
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

// FUNCTION: 0x004597D0
void Renderer::Renderer::ApplyCamera(void *camera, void *viewState)
{
    ICameraInternal *cam = static_cast<ICameraInternal *>(camera);
    cam->ApplyViewport();
    SpeedTree::SetCameraAndLodFactor(cam);

    RenderContext *context = static_cast<RenderContext *>(viewState);
    Math::Matrix4x4f buffer;
    // VC8 returns the projection in caller storage and returns the storage
    // address in EAX.
    typedef Math::Matrix4x4f *(__thiscall * ProjectionGetter)(ICameraInternal *, Math::Matrix4x4f *);
    ProjectionGetter *slots = *reinterpret_cast<ProjectionGetter **>(cam);
    Math::Matrix4x4f *projection = slots[34](cam, &buffer);
    context->projection[0] = projection->row[0];
    context->projection[1] = projection->row[1];
    context->projection[2] = projection->row[2];
    context->projection[3] = projection->row[3];
    context->SetViewMatrix(cam->GetViewMatrix(buffer.m));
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

// FUNCTION: 0x0045A4F0
void Renderer::Renderer::QueueScreenshot(const ShaderParameter &param)
{
    vec2C.push_back(param);
}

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
                physicsDebugMaterial->SelectSemantic(&s_physicsSemanticName);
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

// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    const DisplaySettings *s = &static_cast<const DisplaySettings &>(device->GetDisplaySettings());
    return s->windowed == false;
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

// FUNCTION: 0x0045AFE0
unsigned int GetMinOfLimits(void)
{
    unsigned int a = g_multisampleLimit;
    unsigned int b = g_multisampleRequest;
    if (a < b)
        return a;
    return b;
}
} // namespace Renderer

extern Renderer::RenderContext g_viewState;
bool g_umbraInitialized;
bool g_umbraDrawDisabled;
Renderer::IUmbraRenderer *g_pUmbraRenderer;
Renderer::EclipseUmbraServices *g_umbraServices;
namespace Renderer
{
SubmissionQueueNULL *g_umbraSubmissionQueue;
bool g_umbraSkippedForMultiGpu;
void InitUmbra(bool toolset);
void ShutdownUmbra();
} // namespace Renderer

// FUNCTION: 0x0045B010
void Renderer::ShutdownUmbra()
{
    if (g_umbraInitialized != false)
    {
        g_umbraInitialized = false;
        Umbra::Library::exit();
        Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

        dev->DestroyUmbraRenderer(g_pUmbraRenderer);
        g_pUmbraRenderer = 0;
        if (g_umbraServices != 0)
        {
            delete g_umbraServices;
        }
        g_umbraServices = 0;
        if (g_umbraSubmissionQueue != 0)
        {
            delete g_umbraSubmissionQueue;
        }
        g_umbraSubmissionQueue = 0;
    }
}

namespace Renderer
{
// FUNCTION: 0x0045B1E0
void __cdecl ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    ECBase::ECString depthWrite(L"DepthWrite");
    ECBase::ECString opaque(L"OpaqueDepthWrite");
    ECBase::ECString lowLod(L"DepthWriteLowLOD");
    int a = Graphics::MaterialSemantic::NameToId(depthWrite);
    int b = Graphics::MaterialSemantic::NameToId(opaque);
    int c = Graphics::MaterialSemantic::NameToId(lowLod);
    g_umbraSubmissionQueue->f8 = a;
    g_umbraSubmissionQueue->fC = b;
    g_umbraSubmissionQueue->f10 = c;
}
} // namespace Renderer

// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized)
    {
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetDirectDriver());
        g_pUmbraRenderer = static_cast<IUmbraRenderer *>(driver->GetUmbraRenderer());
        if (toolset)
            g_umbraServices = new EclipseToolsetUmbraServices(g_pUmbraRenderer);
        else
            g_umbraServices = new EclipseUmbraServices(g_pUmbraRenderer);
        Umbra::Library::init(static_cast<Umbra::LibraryDefs::MatrixFormat>(0),
                             static_cast<Umbra::LibraryDefs::Configuration>(1), g_umbraServices);
        g_umbraInitialized = true;
        g_umbraSubmissionQueue = new SubmissionQueueNULL();
        ResolveUmbraDepthPassIds(false);
        Graphics::GraphicsCapabilitiesDriver *caps = driver->GetCapabilities();
        g_umbraSkippedForMultiGpu = caps->gpuCount > 1;
    }
    static_cast<Console::Console *>(Console::Console::Get())->SetField_0x7C(reinterpret_cast<int>(&g_viewState));
}

// FUNCTION: 0x00461990
void *__cdecl Renderer::CreateFrameBufferResource(const wchar_t *name, int kind)
{
    void *pvVar2 = 0;
    if (name != 0)
    {
        ECBase::ECString s(name);
        switch (kind)
        {
        case 0: {
            FBRenderTargetResource *r = new FBRenderTargetResource(s);
            pvVar2 = r;
            break;
        }
        case 2: {
            FBTextureResource *r = new FBTextureResource(s);
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource *r = new FBFloat32Resource(s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource *r = new FBVector4fResource(s);
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource *r = new FBEclipseResource(s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource *r = new FBBackbufferResource(s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}

namespace Renderer
{
typedef General::SafePointer<ObjectNodeLightReference> LightReference;

// FUNCTION: 0x004622F0 Renderer::VectorAtOrEmpty::AtOrEmpty
template <> LightReference *VectorAtOrEmpty<LightReference>::AtOrEmpty(unsigned int index)
{
    if (index < size())
    {
        return &(*this)[index];
    }
    return &s_default;
}
} // namespace Renderer

#include <windows.h>
// Keep the request header's original string layout isolated from the STL.
#include <Renderer/FBEffectRequest.h>
// The effects header contains legacy dependency declarations.
#include "Renderer/FrameBufferEffects.h"

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);
}

// From src/Rendering/0x00457590_Renderer_ApplyFBEffectRequestToLoaded.cpp
// FUNCTION: 0x00457590
void __cdecl Renderer::ApplyFBEffectRequestToLoaded(FBEffectRequest *request)
{
    unsigned count;
    bool found;
    if (request->owner)
    {
        unsigned index = 0;
        count = g_loadedFrameBufferEffects.effects.size();
        found = false;
        do
        {
            if (index >= count)
                break;
            FrameBufferEffect *effect = g_loadedFrameBufferEffects.effects[index];
            if (request->effect.EqualsNoCase(&effect->name))
            {
                found = true;
                AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(
                              &reinterpret_cast<FrameBufferEffect *>(request->owner)->requirements),
                          reinterpret_cast<unsigned>(effect));
                AddUnique(reinterpret_cast<ECBase::ECDynArray<unsigned> *>(&effect->dependents),
                          static_cast<unsigned>(request->owner));
            }
            ++index;
        } while (!found);
    }
}

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

namespace Renderer
{
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);
}

// FUNCTION: 0x004578D0
void Renderer::ProcessFBEffectRequests()
{
    if (s_pendingFBEffectRequests->RawFirst() != 0)
    {
        int cnt = reinterpret_cast<ECBase::ECDynArray<FBEffectRequest *> *>(s_pendingFBEffectRequests)->size();
        if (cnt != 0)
        {
            ECBase::ECString name;
            ECBase::ECDynArray<FrameBufferEffect *> effects(0);
            ECBase::ECDynArray<FBEffectRequest *> *pending =
                reinterpret_cast<ECBase::ECDynArray<FBEffectRequest *> *>(s_pendingFBEffectRequests);
            s_pendingFBEffectRequests = new ECBase::ECDynArray<unsigned int>(0);
            int index = pending->InlineSize() - 1;
            while (index >= 0)
            {
                FBEffectRequest *request = (*pending)[index];
                reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(pending)->RemoveAt(index);
                name = request->file;
                if (!IsFBEffectFileLoaded(&name))
                {
                    s_loadedFBEffectFileNames.push_back(name);
                    LoadFrameBufferEffects(name, &effects);
                    MergeLoadedFBEffects(request, &effects);
                }
                else
                {
                    ApplyFBEffectRequestToLoaded(request);
                }
                index = reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(pending)->size() - 1;
                delete request;
            }
            delete pending;
        }
    }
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

ECBase::ECString Renderer::Renderer::s_physicsMaterialName(L"Physics.mao");
ECBase::ECString Renderer::Renderer::s_physicsSemanticName(L"Default");
