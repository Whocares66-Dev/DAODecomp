// Original translation unit of FrameBufferEffects.obj (0x004557D0..0x00458E80).

#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/PointUA4f.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ValueRef.h"
#include "Resources.h"
#include "SmartData/AttributeFormatters.h"
#include "SmartData/TokenManager.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/VertexElement.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBEffectRequest.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/RenderContext.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/VertexStreamList.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Morph.h"

#undef FindResource

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];
typedef char Renderer__s_smartObject_size[sizeof(SmartData::SmartObject) == 0x58 ? 1 : -1];

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

extern Eclipse::IGraphicsInternal *g_graphics;
extern ECBase::ECString g_emptyString;
extern SmartData::TokenManager *g_tokenManager;

namespace Gff4
{
struct ValueBlock
{
    int pad0[6];
    int base; // +0x18
};

void *ReadStringPtrAt(void *base, int offset);
} // namespace Gff4

namespace Renderer
{
extern float g_effectDeltaTime;
extern ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames;
extern unsigned char g_readCinematicsElements;

void *__cdecl GetPreallocatedResource(int index);
void __cdecl ProcessFBEffectRequests();
void __cdecl SetRenderTarget(void *view, unsigned int slot);
void __cdecl ReleaseRenderTargets(unsigned char release);
void __cdecl BindMainRenderTarget(unsigned char flag);
void *__cdecl GetColorCurveTextureRef(void);
void __cdecl ClearAuxRenderTargets(void);
bool IsFBEffectFileLoaded(ECBase::ECString *name);
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);
void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);
void AddClearedResource(void *effect);
void __cdecl LoadFBEffectFileByName(void *fileName);
void *ResolveCamera(void *node);
} // namespace Renderer

// Non-COMDAT .data globals in GOG order (0x00BF21FC..0x00BF2208)
unsigned char Renderer::g_effectPassFlag = 1;
float g_sceneFocalPlane = 1000.0f;
float Renderer::FrameBufferEffects::s_viewportScaleX = 1.0f;
float Renderer::FrameBufferEffects::s_viewportScaleY = 1.0f;

// Non-COMDAT .bss globals (VC8 lays out file-scope .bss in reverse order -> GOG 0x00C1E8A0..0x00C1E8CC)
ECBase::ECDynArray<Renderer::FBEffectRequest *> *Renderer::s_pendingFBEffectRequests;
int Renderer::FrameBufferEffects::s_mainHeight;
int Renderer::FrameBufferEffects::s_mainWidth;
Renderer::FBRenderTargetResource **Renderer::FrameBufferEffects::s_preallocatedResources;
void *Renderer::FrameBufferEffects::s_fullScreenQuadVertexBuffer;
float Renderer::g_effectDeltaTime;
unsigned char Renderer::g_readCinematicsElements;
unsigned char Renderer::FrameBufferEffects::s_started;
Renderer::FrameBufferEffects *g_currentFrameBufferEffects;
bool g_frameEffectsEnabled;
static unsigned char s_keepOverrideQuad;
void *Renderer::FrameBufferEffects::s_fullScreenQuad;
Graphics::RenderTarget *g_mainRenderTarget;
Graphics::GraphicsDriver *Renderer::FrameBufferEffects::s_driver;

// Dynamically initialized globals in exact GOG .text$yc order (0x00ACE510..0x00ACE660)
namespace Renderer
{
FixedArray<unsigned int> s_boundTargets(0); // 0x00ACE510, .bss 0x00C1E8D0

// FUNCTION: 0x00ACE530 Renderer::`dynamic initializer for 's_renderContext''
// FUNCTION: 0x00AD5410 Renderer::`dynamic atexit destructor for 's_renderContext''
RenderContext s_renderContext; // 0x00ACE530, .bss 0x00C1E930

SmartData::SmartObject s_smartObject; // 0x00ACE550, .bss 0x00C1E8D8

WStringMap<Multithreading::SynchSafePointer<int> > s_sharedTargets(
    Multithreading::SynchSafePointer<int>(0)); // 0x00ACE570, .bss 0x00C1EA80
} // namespace Renderer

Renderer::FrameBufferEffects g_loadedFrameBufferEffects(3);                     // 0x00ACE5A0, .bss 0x00C1EAB0
Renderer::FrameBufferEffects g_screenFrameBufferEffects(3);                     // 0x00ACE5C0, .bss 0x00C1EAC4
ECBase::ECDynArray<Renderer::FBRenderTargetResource *> g_autoClearResources(0); // 0x00ACE5E0, .bss 0x00C1EAD8
Multithreading::Mutex g_renderTargetMutex(1, 0);                                // 0x00ACE600, .bss 0x00C1EAE8
ECBase::ECDynArray<ECBase::ECString> Renderer::s_loadedFBEffectFileNames(0);    // 0x00ACE620, .bss 0x00C1EB08
Multithreading::SynchSafePointer<void> Renderer::g_areaColorCurveTexture(0);    // 0x00ACE640, .bss 0x00C1EB18
Multithreading::SynchSafePointer<void> Renderer::g_defaultColorCurveTexture(0); // 0x00ACE660, .bss 0x00C1EB20

static __forceinline Graphics::RenderTarget **BoundSlot(unsigned i)
{
    if (!(i < (unsigned)Renderer::s_boundTargets.count))
    {
        return &FixedArray<Graphics::RenderTarget *>::s_default;
    }
    return reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.data) + i;
}

static __forceinline Graphics::RenderTarget **SlotRef(unsigned int slot)
{
    Graphics::RenderTarget **p = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (slot < (unsigned)Renderer::s_boundTargets.count)
    {
        p = reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.data) + slot;
    }
    return p;
}

// The reader's four words as the original's inline setter wrote them.
__forceinline void SetList(Gff4::ListReader &list, char *ptr, void *image, unsigned size, unsigned type)
{
    list.base = ptr;
    list.fieldBase = (int)image;
    list.imageSize = size;
    list.elementType = type;
}

__forceinline ::Renderer::FrameBufferEffect *ReadEffect(::Renderer::FrameBufferEffect *&effect)
{
    _ReadWriteBarrier();
    return effect;
}

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, void *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RegisterToken(name, static_cast<SmartData::SmartObject *>(object));
}

// FUNCTION: 0x004557D0
Renderer::FrameBufferResource::FrameBufferResource(const ECBase::ECString &n, int k) : kind(k), exposeMode(2)
{
    dirty = false;
    exposed = false;
    animatable = false;
    name = n;
}

// FUNCTION: 0x00455860
Renderer::IFBGenericSurfaceResource::IFBGenericSurfaceResource(const ECBase::ECString &name, int kind)
    : FrameBufferResource(name, kind)
{
    widthScale = -1.0f;
    heightScale = -1.0f;
    ReadBackBufferSize();
}

// FUNCTION: 0x004558D0 Renderer::FrameBufferResource::~FrameBufferResource

// FUNCTION: 0x004558E0
void Renderer::IFBGenericSurfaceResource::SetFormat(int format)
{
    surfaceFormat = format;
}

// FUNCTION: 0x004558F0
int __cdecl Renderer::LoadFrameBufferEffects(const ECBase::ECString &fileName, void *effectsOut)
{
    int result = FrameBufferEffect::LoadEffectFile(fileName,
                                                   *static_cast<ECBase::ECDynArray<FrameBufferEffect *> *>(effectsOut));
    ProcessFBEffectRequests();
    return result;
}

// FUNCTION: 0x00455910
Renderer::FrameBufferEffect *Renderer::FrameBufferEffect::Create(const wchar_t *name)
{
    return new FrameBufferEffect(name);
}

namespace Renderer
{
// FUNCTION: 0x00455980
int __cdecl ParseFBEffectEvent(const wchar_t *eventName)
{
    if (eventName != 0)
    {
        if (_wcsicmp(eventName, L"start") == 0)
            return 0;
        if (_wcsicmp(eventName, L"stop") == 0)
            return 1;
        if (_wcsicmp(eventName, L"beginframe") == 0)
            return 2;
        if (_wcsicmp(eventName, L"endframe") == 0)
            return 3;
        if (_wcsicmp(eventName, L"staticgeomend") == 0)
            return 6;
        if (_wcsicmp(eventName, L"staticgeomstart") == 0)
            return 5;
        if (_wcsicmp(eventName, L"userdefined") == 0)
            return 10;
        if (_wcsicmp(eventName, L"motiongeometrystart") == 0)
            return 7;
        if (_wcsicmp(eventName, L"motiongeometryend") == 0)
            return 8;
        if (_wcsicmp(eventName, L"distortionmaskend") == 0)
            return 9;
        if (_wcsicmp(eventName, L"staticgeom_end") == 0)
            return 6;
        if (_wcsicmp(eventName, L"staticgeom_start") == 0)
            return 5;
    }
    return 0xb;
}
} // namespace Renderer

// FUNCTION: 0x00455AC0
void *__cdecl Renderer::GetPreallocatedResource(int index)
{
    void *r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = ::Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}

// FUNCTION: 0x00455AE0
void Renderer::SetEffectPassFlag()
{
    if (g_effectPassFlag == false)
    {
        g_effectPassFlag = true;
    }
}

// FUNCTION: 0x00455B00
void Renderer::ClearEffectPassFlag(void)
{
    if (g_effectPassFlag)
    {
        g_effectPassFlag = false;
    }
}

namespace Renderer
{
// FUNCTION: 0x00455B20
void __cdecl SetFlag_0xC1E8B7(unsigned char value)
{
    g_readCinematicsElements = value;
}
} // namespace Renderer

// FUNCTION: 0x00455B30
template <> FixedArray<unsigned int>::FixedArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0)
    {
        data = new unsigned int[count]();
    }
}

// FUNCTION: 0x00455BF0
SmartData::TokenManager *SmartData::TokenManager::Get()
{
    if (g_tokenManager == 0)
    {
        g_tokenManager = new TokenManager();
    }
    return g_tokenManager;
}

// FUNCTION: 0x00455C70
Renderer::FBEffectRequest::FBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file,
                                           const ECBase::ECString &effect)
{
    this->owner = owner;
    this->file = file;
    this->effect = effect;
}

// FUNCTION: 0x00455CF0
void *Gff4::StructReader::GetValueRefById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    unsigned int *tw = GetFieldTypeWord(&fieldId, f);
    unsigned int t = *tw;
    unsigned int raw = GetFieldRawDword(f);
    unsigned int *o = (unsigned int *)out;
    o[0] = (unsigned int)image;
    o[1] = imageSize;
    o[2] = raw;
    o[3] = t;
    return out;
}

// FUNCTION: 0x00455D50
void Renderer::CacheFrameParameters()
{
    Graphics::ICamera *cam = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (cam != 0)
    {
        g_sceneFocalPlane = cam->GetFar();
        g_effectDeltaTime = g_graphics->frameSeconds;
        return;
    }
    g_effectDeltaTime = g_graphics->frameSeconds;
}

// FUNCTION: 0x00455DA0
void Renderer::SetRenderTarget(void *view, unsigned int slot)
{
    if (slot < 5)
    {
        Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
        lock.Lock(-1);
        if (*SlotRef(slot) != (Graphics::RenderTarget *)view &&
            (view == 0 || (((Graphics::RenderTarget *)view)->flags & 0x100) == 0))
        {
            if (*SlotRef(slot) != 0)
            {
                (*SlotRef(slot))->MarkUnbound();
            }
            Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            Graphics::RenderTarget **w;
            if (slot >= (unsigned)s_boundTargets.count)
            {
                w = &FixedArray<Graphics::RenderTarget *>::s_default;
            }
            else
            {
                w = reinterpret_cast<Graphics::RenderTarget **>(s_boundTargets.data) + slot;
            }
            *w = (Graphics::RenderTarget *)view;
            lock.Unlock();
            if (view != 0)
            {
                drv->SetRenderTargetTexture((Graphics::RenderTarget *)view, slot, 1, 1);
            }
            else
            {
                drv->UnbindRenderTarget(slot);
            }
        }
    }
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

namespace Renderer
{
// FUNCTION: 0x00455F50
void FrameBufferEffects::ForgetBoundTarget(void *target)
{
    Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
    unsigned int i = 0;
    void **p = (void **)::Renderer::s_boundTargets.data;
    void **base = (void **)::Renderer::s_boundTargets.data;
    for (; i < 5; ++i, ++p)
    {
        void **cur = (void **)&FixedArray<Graphics::RenderTarget *>::s_default;
        if (i < ::Renderer::s_boundTargets.count)
        {
            cur = p;
        }
        if (*cur == target)
        {
            void **out;
            if (i >= ::Renderer::s_boundTargets.count)
            {
                out = (void **)&FixedArray<Graphics::RenderTarget *>::s_default;
            }
            else
            {
                out = base + i;
            }
            *out = 0;
            return;
        }
    }
}

// FUNCTION: 0x00456000
void __cdecl BindMainRenderTarget(unsigned char flag)
{
    SetRenderTarget(g_mainRenderTarget, 0u);
    if (flag != 0)
    {
        Graphics::IViewport *viewport = g_mainRenderTarget->viewport;
        D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
        dev->ApplyViewport(viewport);
    }
}
} // namespace Renderer

// FUNCTION: 0x00456040
void ::Renderer::FrameBufferEffects::DrawFilterQuad(void *filterP, void *semanticP)
{
    static void *s_overrideQuad;
    FrameBufferFilter *filter = static_cast<FrameBufferFilter *>(filterP);
    Graphics::MaterialSemantic *semantic = (Graphics::MaterialSemantic *)semanticP;
    if (filter != 0)
    {
        if (semantic != 0)
        {
            if (semantic->GetTechnique() != 0)
            {
                if (filter->enabled != 0)
                {
                    void *quad = s_overrideQuad;
                    if (quad == 0)
                    {
                        quad = s_fullScreenQuad;
                    }
                    filter->material->SetSemanticOverride(semantic, 1);
                    bool set = false;
                    if (::Renderer::g_effectPassFlag == 0)
                    {
                        ::Renderer::SetEffectPassFlag();
                        set = true;
                    }
                    filter->material->Render(quad, &::Renderer::s_renderContext, 1);
                    if (set)
                    {
                        ::Renderer::ClearEffectPassFlag();
                    }
                    if (s_overrideQuad != 0 && s_keepOverrideQuad == 0)
                    {
                        s_overrideQuad = 0;
                    }
                }
            }
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x004560D0
void *GetColorCurveTextureRef(void)
{
    void *p = &g_defaultColorCurveTexture;
    if (g_areaColorCurveTexture.target != 0)
    {
        p = &g_areaColorCurveTexture;
    }
    return p;
}
} // namespace Renderer

// FUNCTION: 0x00456140
void *Gff4::ReadStringPtrAt(void *base, int offset)
{
    int v;
    memcpy(&v, static_cast<const char *>(base) + offset, sizeof(v));
    if (v != -1)
    {
        return static_cast<char *>(base) + v + 4;
    }
    return L"";
}

// FUNCTION: 0x00456230
unsigned int Gff4::ListReader::GetCount()
{
    if (first != 0)
    {
        return *first;
    }
    return 0;
}

// FUNCTION: 0x00456240
Renderer::ClearColor Renderer::FrameBufferResource::GetClearColor() const
{
    return static_cast<const FBRenderTargetResource *>(this)->autoClearColor.color;
}

namespace Renderer
{
// FUNCTION: 0x00456260
void __cdecl ClearAuxRenderTargets(void)
{
    unsigned int slot = 1;
    do
    {
        SetRenderTarget(0, slot);
        slot = slot + 1;
    } while (slot < 5);
}
} // namespace Renderer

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
        if (name->EqualsNoCase(*other))
            found = true;
        ++i;
    }
    return found;
}

// FUNCTION: 0x00456320 Math::PointUA4f::GetOrigin

// FUNCTION: 0x00456370
inline __declspec(noinline) void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        char *base = (char *)p + p[6];
        return Gff4::ReadStringPtrAt(base, (int)(dataPtr + ((int *)field)[2] - base));
    }
    return *(void **)defaultValue;
}

// FUNCTION: 0x004564F0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup>::AddNamedMember
void dao_emit_AddNamedMember(
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup> *table,
    const ECBase::ECString &name, SmartData::IAttribute *member)
{
    table->AddNamedMember(name, member);
}

// FUNCTION: 0x00456540 SmartData::TokenManager::RegisterToken

// FUNCTION: 0x00456590
void __cdecl ::Renderer::FrameBufferEffects::OnResize(int width, int height, int targetWidth, int targetHeight,
                                                      unsigned char force)
{
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    Graphics::RenderTarget *rt = g_mainRenderTarget;
    bool same = (s_mainWidth == width) & (s_mainHeight == height);
    if (rt != 0)
    {
        scaleX = (float)(unsigned int)targetWidth / (float)rt->GetWidth();
        scaleY = (float)(unsigned int)targetHeight / (float)g_mainRenderTarget->GetHeight();
        same = same & (s_viewportScaleX == scaleX);
        same = same & (s_viewportScaleY == scaleY);
    }
    if (same != true || force != 0)
    {
        s_mainWidth = width;
        s_viewportScaleX = scaleX;
        s_mainHeight = height;
        s_viewportScaleY = scaleY;
        for (unsigned i = 0; i < g_loadedFrameBufferEffects.effects.size(); ++i)
        {
            ReadEffect(g_loadedFrameBufferEffects.effects[i])->Refresh();
        }
        for (unsigned i = 0; i < g_screenFrameBufferEffects.effects.size(); ++i)
        {
            ReadEffect(g_screenFrameBufferEffects.effects[i])->Refresh();
        }
        if (g_currentFrameBufferEffects != 0)
        {
            for (unsigned i = 0; i < g_currentFrameBufferEffects->effects.size(); ++i)
            {
                ReadEffect(g_currentFrameBufferEffects->effects[i])->Refresh();
            }
        }
    }
}

// FUNCTION: 0x00456740
void *Gff4::StructReader::ReadStringById(unsigned int id, void *defaultString)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    return ReadStringPtr(f, defaultString);
}

// FUNCTION: 0x00456990
inline __declspec(noinline) void *Gff4::StructReader::ReadList(void *field, void *valueRef)
{
    if (valueRef != 0)
    {
        int idx = *(int *)(dataPtr + ((ValueRef *)valueRef)->offset);
        if (idx != -1)
        {
            unsigned int count = (unsigned short)((ValueRef *)valueRef)->imageSize;
            unsigned int *img = (unsigned int *)(unsigned int)image;
            unsigned int size = imageSize;
            ListReader *lr = (ListReader *)field;
            lr->listAddress = (int)img + idx + ((ImageHeader *)img)->dataBase;
            lr->elementType = count;
            lr->imageAddress = (unsigned int)img;
            lr->imageSize = size;
            return field;
        }
    }
    ListReader *lr = (ListReader *)field;
    lr->listAddress = 0;
    lr->imageAddress = 0;
    lr->imageSize = 0;
    lr->elementType = -1;
    return field;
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

// FUNCTION: 0x00456B40
void *Gff4::StructReader::ReadListById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    ReadList(out, f);
    return out;
}

namespace Gff4
{
// FUNCTION: 0x00456B80
float ValueRef::ReadFloat()
{
    return *(float *)(reinterpret_cast<char *>(block) + block->base + offset);
}

// FUNCTION: 0x00456B90
Math::Vector4f ValueRef::ReadVector4()
{
    return *(Math::Vector4f *)(reinterpret_cast<char *>(block) + block->base + offset);
}
} // namespace Gff4

// FUNCTION: 0x00456C10
void ::Renderer::FrameBufferEffects::SendEvent(void *arg)
{
    if (enabled == 0)
    {
        return;
    }
    FrameBufferEffect **cur = effects.RawFirst();
    int n = 0;
    if (cur != 0)
    {
        n = ((int)effects.RawLast() - (int)cur) >> 2;
    }
    FrameBufferEffect **begin;
    if (cur != 0 && n != 0)
    {
        if (cur > effects.RawLast())
        {
            _invalid_parameter_noinfo();
        }
        if (cur >= effects.RawLast())
        {
            _invalid_parameter_noinfo();
        }
        begin = cur;
    }
    else
    {
        begin = 0;
    }
    unsigned int count = effects.RawFirst() == 0 ? 0 : ((int)effects.RawLast() - (int)effects.RawFirst()) >> 2;
    unsigned char on = g_frameEffectsEnabled;
    for (unsigned int i = 0; i < count; ++i)
    {
        FrameBufferEffect *e = begin[i];
        if (on != 0 || e->availability88 != 0)
        {
            e->Run(arg);
        }
    }
}

// FUNCTION: 0x00456CA0
::Renderer::FrameBufferEffect * ::Renderer::FrameBufferEffects::Find(ECBase::ECString *name)
{
    unsigned count = Size();
    FrameBufferEffect **arr = Data();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString *s = &arr[i]->name;
            if (s->EqualsNoCase(*name))
                return arr[i];
            i = i + 1;
        } while (i < count);
    }
    return 0;
}

// FUNCTION: 0x00456D20
void ::Renderer::FrameBufferEffects::ClearTargets()
{
    FBRenderTargetResource **begin;
    FBRenderTargetResource **end;
    g_autoClearResources.GetRange(&begin, &end);
    Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
    ::Renderer::ClearColor c;
    c.r = 0.0f;
    c.g = 0.0f;
    c.b = 0.0f;
    c.a = 0.0f;
    drv->GetClearColor(&c.r, &c.g, &c.b, &c.a);
    for (FBRenderTargetResource **it = begin; it < end; ++it)
    {
        FBRenderTargetResource *res = *it;
        Graphics::RenderTarget *target = res->renderTarget;
        drv->SetRenderTargetTexture(target, 0, 1, 1);
        ::Renderer::ClearColor cc = res->GetClearColor();
        drv->SetClearColor(cc.r, cc.g, cc.b, cc.a);
        drv->Clear((unsigned int)res->clearFlags);
        target->flags &= ~0x100u;
    }
    drv->SetRenderTargetTexture(g_mainRenderTarget, 0, 1, 1);
    Graphics::RenderTarget **slot = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (::Renderer::s_boundTargets.count > 0)
    {
        slot = (Graphics::RenderTarget **)::Renderer::s_boundTargets.data;
    }
    *slot = g_mainRenderTarget;
    drv->SetClearColor(c.r, c.g, c.b, c.a);
}

namespace Renderer
{
// FUNCTION: 0x00456E60
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name)
{
    return g_loadedFrameBufferEffects.Find(name);
}
} // namespace Renderer

// FUNCTION: 0x00456E70
void ::Renderer::FrameBufferEffects::TriggerEvent(int event)
{
    if (event == 2 && g_graphics != 0)
    {
        Graphics::ISceneInstance *s = g_graphics->GetCurrentScene();
        if (s != 0)
        {
            void *node = s->GetCamera();
            ::Renderer::ICameraInternal *cam = (::Renderer::ICameraInternal *)::Renderer::ResolveCamera(node);
            if (cam != 0)
            {
                cam->ApplyViewport();
            }
        }
    }
    g_loadedFrameBufferEffects.SendEvent((void *)event);
    if (g_currentFrameBufferEffects != 0)
    {
        g_currentFrameBufferEffects->SendEvent((void *)event);
    }
    g_screenFrameBufferEffects.SendEvent((void *)event);
}

// FUNCTION: 0x00456EE0
void ::Renderer::FrameBufferEffects::BlendValuesFrom(void *other, float t)
{
    if (other == 0)
    {
        return;
    }
    FrameBufferEffects *o = (FrameBufferEffects *)other;
    FrameBufferEffects *self = this;
    FrameBufferEffect **first = self->effects.RawFirst();
    unsigned count = (first == 0) ? 0 : (((char *)self->effects.RawLast() - (char *)first) >> 2);
    FrameBufferEffect **f;
    if (first != 0)
    {
        if (self->Size() != 0)
        {
            if (first > self->effects.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            if (first >= self->effects.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            f = first;
        }
        else
        {
            f = 0;
        }
    }
    else
    {
        f = 0;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *e = f[i];
        void *found = o->Find(&e->name);
        if (found != 0)
        {
            f[i]->BlendFrom(found, t);
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x00456F70
void FrameBufferEffects::RemoveAutoClearTarget(void *target)
{
    g_autoClearResources.RemoveValue(*(FBRenderTargetResource **)&target);
}
} // namespace Renderer

struct FrameBufferEffectLayerLess
{
    bool operator()(const ::Renderer::FrameBufferEffect *a, const ::Renderer::FrameBufferEffect *b) const
    {
        if (a->layer <= b->layer)
        {
            return true;
        }
        return false;
    }
};

// FUNCTION: 0x00457060 std::_Sort<Renderer::FrameBufferEffect * *,int>

// FUNCTION: 0x00457150
int __cdecl Renderer::FBEclipseResource::IsRegistered(void *key)
{
    return s_sharedTargets.map.find(*static_cast<const ECBase::ECString *>(key)) != s_sharedTargets.map.end();
}

// FUNCTION: 0x00457250
void ::Renderer::FrameBufferEffects::Sort()
{
    union {
        unsigned char c;
        int i;
    } flag;
    ::Renderer::FrameBufferEffect **lastp = this->effects.RawLast();
    flag.c = 0;
    if (this->effects.RawFirst() > lastp)
    {
        _invalid_parameter_noinfo();
    }
    ::Renderer::FrameBufferEffect **firstp = this->effects.RawFirst();
    if (firstp > this->effects.RawLast())
    {
        _invalid_parameter_noinfo();
    }
    std::_Sort(firstp, lastp, (int)(lastp - firstp), reinterpret_cast<FrameBufferEffectLayerLess &>(flag));
}

// FUNCTION: 0x004572A0 ECBase::ECDynArray<Renderer::FrameBufferEffect *>::ReserveIfAboveSize

// FUNCTION: 0x004572D0
::Renderer::FrameBufferEffects::FrameBufferEffects(unsigned int reserve) : effects(0)
{
    enabled = 1;
    effects.ReserveIfAboveSize(reserve);
}

// FUNCTION: 0x00457330
unsigned int ::Renderer::FrameBufferEffects::LoadAndAdd(void *name, bool enabled)
{
    ECBase::ECDynArray< ::Renderer::FrameBufferEffect *> local(0);
    unsigned int count = LoadFrameBufferEffects(*static_cast<const ECBase::ECString *>(name), &local);
    if (count != 0)
    {
        bool en = enabled;
        for (unsigned int i = 0; i < count; ++i)
        {
            FrameBufferEffect *effect = local[i];
            if (effect != 0)
            {
                effect->SetEnabled(en);
                effects.push_back(effect);
            }
        }
        Sort();
    }
    return count;
}

namespace Renderer
{
// FUNCTION: 0x00457400
void FrameBufferEffects::Add(void *effect, unsigned char sort)
{
    if (effect != 0)
    {
        effects.push_back(*(FrameBufferEffect **)&effect);
        if (sort != 0)
        {
            Sort();
        }
    }
}

// FUNCTION: 0x00457430
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects)
{
    unsigned i = 0;
    struct
    {
        unsigned char pad0, pad1, pad2;
        bool handled;
        unsigned count;
        FrameBufferEffect *dependency;
    } loop;

    loop.handled = request->owner == 0;
    loop.count = effects->size();
    _ReadWriteBarrier();
    while (i < loop.count)
    {
        FrameBufferEffect *effect = (*effects)[i];
        FrameBufferEffect *loaded = FindFrameBufferEffect(&effect->name);
        if (loaded)
        {
            if (loaded != effect)
            {
                delete effect;
                (*effects)[i] = loaded;
                effect = loaded;
            }
        }
        else
        {
            g_loadedFrameBufferEffects.Add(effect, 0);
        }

        if (!loop.handled && request->effect.EqualsNoCase(effect->name))
        {
            loop.handled = true;
            FrameBufferEffect *owner = request->owner;
            loop.dependency = effect;
            AddUnique(&owner->requirements, loop.dependency);
            loop.dependency = request->owner;
            AddUnique(&effect->dependents, loop.dependency);
        }
        ++i;
    }

    if (loop.count == 0)
        return;
    g_loadedFrameBufferEffects.Sort();
}
} // namespace Renderer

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
            if (request->effect.EqualsNoCase(effect->name))
            {
                found = true;
                FrameBufferEffect *dep = effect;
                AddUnique(&request->owner->requirements, dep);
                FrameBufferEffect *owner = request->owner;
                AddUnique(&effect->dependents, owner);
            }
            ++index;
        } while (!found);
    }
}

// FUNCTION: 0x00457860
void ::Renderer::FrameBufferEffects::DeleteAll()
{
    unsigned count = effects.size();
    if (count != 0)
    {
        do
        {
            delete effects[count - 1];
            --count;
        } while (count > 0);
    }
    effects.Clear(false);
}

// FUNCTION: 0x004578D0
void Renderer::ProcessFBEffectRequests()
{
    if (s_pendingFBEffectRequests->RawFirst() != 0)
    {
        int cnt = s_pendingFBEffectRequests->size();
        if (cnt != 0)
        {
            ECBase::ECString name;
            ECBase::ECDynArray<FrameBufferEffect *> effects(0);
            ECBase::ECDynArray<FBEffectRequest *> *pending = s_pendingFBEffectRequests;
            s_pendingFBEffectRequests = new ECBase::ECDynArray<FBEffectRequest *>(0);
            int index = pending->InlineSize() - 1;
            while (index >= 0)
            {
                FBEffectRequest *request = (*pending)[index];
                pending->RemoveAt(index);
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
                index = pending->size() - 1;
                delete request;
            }
            delete pending;
        }
    }
}

// FUNCTION: 0x00457AA0
void Renderer::QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file,
                                    const ECBase::ECString &effect)
{
    FBEffectRequest *p = new FBEffectRequest(owner, file, effect);
    s_pendingFBEffectRequests->push_back(p);
}

// FUNCTION: 0x00457B30
void Renderer::AddClearedResource(void *effect)
{
    g_autoClearResources.push_back(*(FBRenderTargetResource **)&effect);
}

// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if ((int)FrameBufferEffects::s_fullScreenQuad == 0)
    {
        float v[20];
        GraphicsStructures::VertexElement elems[3];
        int zero = 0;
        elems[0].type = 2;
        elems[0].usage = zero;
        elems[0].method = zero;
        elems[0].offset = zero;
        elems[0].stream = zero;
        elems[0].usageIndex = zero;
        elems[1].type = 1;
        elems[1].usage = 5;
        elems[1].offset = 0xc;
        elems[1].method = zero;
        elems[1].stream = zero;
        elems[1].usageIndex = zero;
        elems[2].stream = -1;

        DisplaySettings dims = FrameBufferEffects::s_driver->GetDisplaySettings();
        float fw = (float)(unsigned int)dims.width;
        float halfW = (float)(0.5 / fw);
        float fh = (float)(unsigned int)dims.height;
        float halfH = (float)(0.5 / fh);
        v[0] = -(1.0f / fw + 1.0f);
        v[1] = 1.0f / fh + 1.0f;
        v[2] = 0.0f;
        v[3] = halfW;
        v[4] = halfH;
        v[5] = -(1.0f / fw + 1.0f);
        v[6] = -(1.0f / fh + 1.0f);
        v[7] = 0.0f;
        v[8] = halfW;
        v[9] = halfH + 1.0f;
        v[10] = 1.0f / fw + 1.0f;
        v[11] = 1.0f / fh + 1.0f;
        v[12] = 0.0f;
        v[13] = halfW + 1.0f;
        v[14] = halfH;
        v[15] = 1.0f / fw + 1.0f;
        v[16] = -(1.0f / fh + 1.0f);
        v[17] = 0.0f;
        v[18] = halfW + 1.0f;
        v[19] = halfH + 1.0f;

        FrameBufferEffects::s_fullScreenQuadVertexBuffer =
            FrameBufferEffects::s_driver->CreateVertexStream(v, sizeof(v), 2, 1, false, false);

        ECBase::ECDynArray<VertexStreamEntry> streams(0);
        VertexStreamEntry binding;
        binding.stream = FrameBufferEffects::s_fullScreenQuadVertexBuffer;
        binding.byteOffset = 0;
        binding.offset = 0;
        binding.stride = 20;
        streams.push_back(binding);

        FrameBufferEffects::s_fullScreenQuad = FrameBufferEffects::s_driver->CreateBatch(&streams, 4, 1, 0, elems, 0);
    }
}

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
                    if (effectName.EqualsNoCase(effects[i]->GetName()) == true)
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
                            value.imageSize = imageSize;
                            value.type = type;
                            switch (kind)
                            {
                            case 3:
                                static_cast<FBFloat32Resource *>(resource)->SetValue(value.ReadFloat());
                                break;
                            case 4: {
                                Math::VectorUA4f v(value.ReadVector4());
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

// FUNCTION: 0x00458190
void __cdecl Renderer::LoadFBEffectFileByName(void *fileName)
{
    bool isDefault = ((ECBase::ECString *)fileName)->operator==(g_emptyString);
    ECBase::ECString copy(isDefault ? (const ECBase::ECString &)ECBase::ECString(L"da_init")
                                    : *(const ECBase::ECString *)fileName);
    QueueFBEffectRequest(0, copy, copy);
    ProcessFBEffectRequests();
}

namespace Renderer
{
// FUNCTION: 0x00458260
FrameBufferEffects::~FrameBufferEffects()
{
    DeleteAll();
}
} // namespace Renderer

// FUNCTION: 0x004582B0
void ::Renderer::FrameBufferEffects::LoadFile(Resources *resource, FrameBufferEffects *manager)
{
    Resources *res = (Resources *)resource;
    unsigned int size = (unsigned int)res->Size();
    void *data = res->Data();
    Gff4::ImageView view;
    view.data = data;
    view.size = size;
    if (data != 0 && size > 0x1c && ((int *)data)[0] == 0x20464647 && ((int *)data)[1] == 0x302e3456)
    {
        Gff4::StructReader reader;
        view.GetRootStructReader(&reader);
        Gff4::Field *f = reader.GetTemplateView().FindFieldById(0xbcf);
        if (f != 0)
        {
            Gff4::StructReader sub = reader.GetStructField(f);
            FrameBufferEffect *p = ::Renderer::LoadFBEffectFromGFF(&sub);
            if (p != 0)
            {
                ((::Renderer::FrameBufferEffect *)p)->SetEnabled(true);
                ((FrameBufferEffects *)manager)->Add(p, 1);
            }
        }
        else
        {
            Gff4::ListReader list;
            Gff4::Field *g = reader.GetTemplateView().FindFieldById(0xbd2);
            if (g != 0)
            {
                int idx = *(int *)(reader.dataPtr + g->offset);
                if (idx != -1)
                {
                    SetList(list, (char *)((int)reader.image + idx + *(int *)((char *)reader.image + 0x18)),
                            reader.image, reader.imageSize, *(unsigned short *)&g->typeWord);
                    if (list.base != 0)
                    {
                        unsigned int count = *(unsigned int *)list.base;
                        unsigned int i = 0;
                        if (count > 0)
                        {
                            do
                            {
                                Gff4::StructReader elem = list.GetStructElement(i);
                                FrameBufferEffect *p = ::Renderer::LoadFBEffectFromGFF(&elem);
                                if (p != 0)
                                {
                                    ((::Renderer::FrameBufferEffect *)p)->SetEnabled(true);
                                    ((FrameBufferEffects *)manager)->Add(p, 0);
                                }
                                i++;
                            } while (i < count);
                        }
                        ((FrameBufferEffects *)manager)->Sort();
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00458420 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=
template <>
Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(GraphicsStructures::Morph *object)
{
    if (target != object)
    {
        if (target != 0)
        {
            target->Remove((unsigned int)this, weak);
        }
        target = object;
        weak = false;
        if (object != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(object)->AddHolder(this, false);
        }
    }
    return *this;
}

// FUNCTION: 0x00458470
void __cdecl String::ToFloat(const ECBase::ECString &text, float *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00458520 String::FromFloat
extern __declspec(selectany) void(__cdecl *const g_emit_String_FromFloat)(float *,
                                                                          ECBase::ECString *) = &String::FromFloat;

// FUNCTION: 0x00458620
Renderer::FBRenderTargetResource::FBRenderTargetResource(const ECBase::ECString &name)
    : IFBGenericSurfaceResource(name, 0), textureHandle(0)
{
    const Math::PointUA4f &o = Math::PointUA4f::GetOrigin();
    autoClearColor = *(const Vec4Field *)&o;
    clearFlags = 1;
    // Preserve the cleanup state when InitFields is defined in this translation
    // unit.
    void (FBRenderTargetResource::*initialize)() = &FBRenderTargetResource::InitFields;
    (this->*initialize)();
}

// FUNCTION: 0x00458720
void ::Renderer::FrameBufferEffects::Shutdown()
{
    if (g_mainRenderTarget != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyRenderTarget(g_mainRenderTarget);
        g_mainRenderTarget = 0;
    }
    if (s_preallocatedResources != 0)
    {
        if (s_preallocatedResources[0] != 0)
        {
            FBRenderTargetResource *e = s_preallocatedResources[0];
            if (e != 0)
            {
                delete e;
            }
        }
        ::operator delete(s_preallocatedResources);
        s_preallocatedResources = 0;
    }
    if (s_fullScreenQuad != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyBatch((Graphics::Batch *)s_fullScreenQuad);
        s_fullScreenQuad = 0;
    }
    if (s_fullScreenQuadVertexBuffer != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyStream((Graphics::RenderStream *)s_fullScreenQuadVertexBuffer);
        s_fullScreenQuadVertexBuffer = 0;
    }
    g_loadedFrameBufferEffects.DeleteAll();
    ECBase::ECDynArray<FBEffectRequest *> *p = ::Renderer::s_pendingFBEffectRequests;
    delete p;
    ::Renderer::s_sharedTargets.map.clear();
    g_loadedFrameBufferEffects.DeleteAll();
    g_screenFrameBufferEffects.DeleteAll();
    ::Renderer::g_areaColorCurveTexture = static_cast<void *>(0);
    ::Renderer::g_defaultColorCurveTexture = static_cast<void *>(0);
    s_started = 0;
    g_frameEffectsEnabled = 0;
}

// FUNCTION: 0x00458850
void ::Renderer::FrameBufferEffects::CreatePreallocatedResource()
{
    s_preallocatedResources = (FBRenderTargetResource **)::operator new(4);
    int a = g_mainRenderTarget->GetWidth();
    int b = g_mainRenderTarget->GetHeight();
    FBRenderTargetResource *r =
        new FBRenderTargetResource(static_cast<const ECBase::ECString &>(L"PreallocatedResource"));
    r->width = a;
    r->height = b;
    r->SetFormat(3);
    if (r->Create())
    {
        *s_preallocatedResources = r;
        r->SetTextureParam8(1.0f);
        r->SetTextureParamC(1.0f);
        return;
    }
    delete r;
    *s_preallocatedResources = 0;
}

namespace Renderer
{
// FUNCTION: 0x00458990
void FrameBufferEffects::SetAreaColorCurve(void *name)
{
    reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> &>(g_areaColorCurveTexture)
        .operator=(TexManager::TextureManager::Get()->Load(*static_cast<const ECBase::ECString *>(name), 1, 0));
}

// FUNCTION: 0x00458A10
void FrameBufferEffects::ClearAreaColorCurve(void)
{
    g_areaColorCurveTexture = static_cast<void *>(0);
}
} // namespace Renderer

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<int> >::~WStringMap<Multithreading::SynchSafePointer<int> >

// FUNCTION: 0x00458B10
void ::Renderer::FrameBufferEffects::Startup(void *device, void *initialEffects)
{
    if (s_started == 0)
    {
        s_driver = (Graphics::GraphicsDriver *)device;
        g_renderTargetMutex.Lock(-1);
        s_boundTargets.Resize(5);
        Graphics::RenderTarget **slot = s_boundTargets.count <= 0 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                                                  : (Graphics::RenderTarget **)s_boundTargets.data;
        *slot = 0;
        slot = s_boundTargets.count <= 1 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 1;
        *slot = 0;
        slot = s_boundTargets.count <= 2 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 2;
        *slot = 0;
        slot = s_boundTargets.count <= 3 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 3;
        *slot = 0;
        slot = s_boundTargets.count <= 4 ? &FixedArray<Graphics::RenderTarget *>::s_default
                                         : (Graphics::RenderTarget **)s_boundTargets.data + 4;
        *slot = 0;
        g_renderTargetMutex.Unlock();

        g_mainRenderTarget = s_driver->CreateBackBufferRenderTarget(0, 1);
        g_mainRenderTarget->widthScale = 1.0f;
        g_mainRenderTarget->heightScale = 1.0f;

        CreatePreallocatedResource();
        s_pendingFBEffectRequests = new ECBase::ECDynArray<FBEffectRequest *>(0);

        CreateFullScreenQuad();

        RegisterTokenObject(L"FrameBuffer", &::Renderer::s_smartObject);

        LoadFBEffectFileByName(initialEffects);
        reinterpret_cast<Multithreading::SynchSafePointer<Graphics::Texture> &>(g_defaultColorCurveTexture) =
            TexManager::TextureManager::Get()->Load(static_cast<const ECBase::ECString &>(L"da_defaultcc"), 1, 0);
        s_started = 1;
        g_frameEffectsEnabled = 1;
    }
}

namespace Renderer
{
// FUNCTION: 0x00458E50
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<int> *handle)
{
    if (handle->target != 0)
    {
        Multithreading::SynchSafePointer<int> &entry = s_sharedTargets.map[name];
        entry = *handle;
    }
}

// FUNCTION: 0x00458E80
void *__cdecl GetSharedTarget(void *name)
{
    return &s_sharedTargets.map[*static_cast<const ECBase::ECString *>(name)];
}
} // namespace Renderer
