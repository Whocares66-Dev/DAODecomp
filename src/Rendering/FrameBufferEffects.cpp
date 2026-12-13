// Original translation unit of FrameBufferEffects.obj (0x004557D0..0x00458E80).

#include "PCH/GraphicsPCH.h"
#include "Math/PointUA4f.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ValueRef.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListReader.h"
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
#include "Graphics/VertexRenderStream.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "Renderer/EclipseUmbraCommander.h"
#include <wchar.h>

#undef FindResource

extern template class Multithreading::SynchSafePointer<Graphics::MaterialState>;
extern template class Multithreading::SynchSafePointer<Graphics::Texture>;

extern Eclipse::IGraphicsInternal *g_graphics;
extern ECBase::ECString g_emptyString;
extern SmartData::TokenManager *g_tokenManager;

namespace Renderer
{
extern float g_effectDeltaTime;
extern ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames;
extern unsigned char g_readCinematicsElements;

void __cdecl SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot);
void __cdecl ReleaseRenderTargets(unsigned char release);
void __cdecl BindMainRenderTarget(unsigned char flag);
bool IsFBEffectFileLoaded(ECBase::ECString *name);
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);
void AddClearedResource(FBRenderTargetResource *effect);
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
Graphics::RenderStream *Renderer::FrameBufferEffects::s_fullScreenQuadVertexBuffer;
float Renderer::g_effectDeltaTime;
unsigned char Renderer::g_readCinematicsElements;
unsigned char Renderer::FrameBufferEffects::s_started;
Renderer::FrameBufferEffects *g_currentFrameBufferEffects;
bool g_frameEffectsEnabled;
Graphics::Batch *Renderer::FrameBufferEffects::s_fullScreenQuad;
Graphics::RenderTarget *g_mainRenderTarget;
Graphics::GraphicsDriver *Renderer::FrameBufferEffects::s_driver;

// Dynamically initialized globals in exact GOG .text$yc order (0x00ACE510..0x00ACE660)
namespace Renderer
{
// FUNCTION: 0x00ACE510 Renderer::`dynamic initializer for 's_boundTargets''
// FUNCTION: 0x00AD5400 Renderer::`dynamic atexit destructor for 's_boundTargets''
FixedArray<Graphics::RenderTarget *> s_boundTargets(0); // 0x00ACE510, .bss 0x00C1E8D0

// FUNCTION: 0x00ACE530 Renderer::`dynamic initializer for 's_renderContext''
// FUNCTION: 0x00AD5410 Renderer::`dynamic atexit destructor for 's_renderContext''
RenderContext s_renderContext; // 0x00ACE530, .bss 0x00C1E930

// FUNCTION: 0x00ACE550 Renderer::`dynamic initializer for 's_smartObject''
// FUNCTION: 0x00AD53D0 Renderer::`dynamic atexit destructor for 's_smartObject''
SmartData::SmartObject s_smartObject; // 0x00ACE550, .bss 0x00C1E8D8

// FUNCTION: 0x00ACE570 Renderer::`dynamic initializer for 's_sharedTargets''
// FUNCTION: 0x00AD5480 Renderer::`dynamic atexit destructor for 's_sharedTargets''
WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> > s_sharedTargets(
    Multithreading::SynchSafePointer<Graphics::Texture>(0)); // 0x00ACE570, .bss 0x00C1EA80
} // namespace Renderer

// FUNCTION: 0x00ACE5A0 `dynamic initializer for 'g_loadedFrameBufferEffects''
// FUNCTION: 0x00AD5460 `dynamic atexit destructor for 'g_loadedFrameBufferEffects''
Renderer::FrameBufferEffects g_loadedFrameBufferEffects(3); // 0x00ACE5A0, .bss 0x00C1EAB0
// FUNCTION: 0x00ACE5C0 `dynamic initializer for 'g_screenFrameBufferEffects''
// FUNCTION: 0x00AD5470 `dynamic atexit destructor for 'g_screenFrameBufferEffects''
Renderer::FrameBufferEffects g_screenFrameBufferEffects(3); // 0x00ACE5C0, .bss 0x00C1EAC4
// FUNCTION: 0x00ACE5E0 `dynamic initializer for 'g_autoClearResources''
// FUNCTION: 0x00AD5420 `dynamic atexit destructor for 'g_autoClearResources''
ECBase::ECDynArray<Renderer::FBRenderTargetResource *> g_autoClearResources(0); // 0x00ACE5E0, .bss 0x00C1EAD8
// FUNCTION: 0x00ACE600 `dynamic initializer for 'g_renderTargetMutex''
// FUNCTION: 0x00AD53E0 `dynamic atexit destructor for 'g_renderTargetMutex''
Multithreading::Mutex g_renderTargetMutex(1, 0); // 0x00ACE600, .bss 0x00C1EAE8
// FUNCTION: 0x00ACE620 Renderer::`dynamic initializer for 's_loadedFBEffectFileNames''
// FUNCTION: 0x00AD5450 Renderer::`dynamic atexit destructor for 's_loadedFBEffectFileNames''
ECBase::ECDynArray<ECBase::ECString> Renderer::s_loadedFBEffectFileNames(0); // 0x00ACE620, .bss 0x00C1EB08
// FUNCTION: 0x00ACE640 Renderer::`dynamic initializer for 'g_areaColorCurveTexture''
// FUNCTION: 0x00AD5430 Renderer::`dynamic atexit destructor for 'g_areaColorCurveTexture''
Multithreading::SynchSafePointer<Graphics::Texture> Renderer::g_areaColorCurveTexture(0); // 0x00ACE640, .bss 0x00C1EB18
// FUNCTION: 0x00ACE660 Renderer::`dynamic initializer for 'g_defaultColorCurveTexture''
// FUNCTION: 0x00AD5440 Renderer::`dynamic atexit destructor for 'g_defaultColorCurveTexture''
Multithreading::SynchSafePointer<Graphics::Texture> Renderer::g_defaultColorCurveTexture(
    0); // 0x00ACE660, .bss 0x00C1EB20

// The reader's four words as the original's inline setter wrote them.
inline void SetList(Gff4::ListReader &list, char *ptr, Gff4::FileHeader *image, unsigned size, unsigned type)
{
    list.base = ptr;
    list.image = image;
    list.imageSize = size;
    list.elementType = type;
}

inline ::Renderer::FrameBufferEffect *ReadEffect(::Renderer::FrameBufferEffect *&effect)
{
    return effect;
}

template <class T> static inline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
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
int __cdecl Renderer::LoadFrameBufferEffects(const ECBase::ECString &fileName,
                                             ECBase::ECDynArray<FrameBufferEffect *> *effectsOut)
{
    int result = FrameBufferEffect::LoadEffectFile(fileName, *effectsOut);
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
Renderer::FBRenderTargetResource *__cdecl Renderer::GetPreallocatedResource(int index)
{
    FBRenderTargetResource *r = 0;
    if (index > 0 && static_cast<unsigned>(index) <= 1)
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

// FUNCTION: 0x00455B90 std::_Push_heap<Renderer::FrameBufferEffect **,int,Renderer::FrameBufferEffect *,FrameBufferEffectLayerLess>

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
Gff4::GenericRef *Gff4::StructReader::GetValueRefById(GenericRef *out, unsigned int fieldId)
{
    Gff4::TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    unsigned int *tw = GetFieldTypeWord(&fieldId, f);
    unsigned int t = *tw;
    unsigned int raw = GetFieldRawDword(f);
    out->image = image;
    out->imageSize = imageSize;
    out->a = raw;
    out->typeIndex = t;
    return out;
}

// FUNCTION: 0x00455D50
void Renderer::CacheFrameParameters()
{
    Graphics::ICamera *cam = g_graphics->GetCurrentScene()->GetCamera();
    if (cam != 0)
    {
        g_sceneFocalPlane = cam->GetFar();
        g_effectDeltaTime = g_graphics->frameSeconds;
        return;
    }
    g_effectDeltaTime = g_graphics->frameSeconds;
}

// FUNCTION: 0x00455DA0
void Renderer::SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot)
{
    if (slot < 5)
    {
        Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
        lock.Lock(-1);
        if (*s_boundTargets.At(slot) != view && (view == 0 || (view->flags & 0x100) == 0))
        {
            if (*s_boundTargets.At(slot) != 0)
            {
                (*s_boundTargets.At(slot))->MarkUnbound();
            }
            Graphics::GraphicsDriver *drv = D3DDriver::GetCurrentDriver();
            Graphics::RenderTarget **w;
            if (slot >= s_boundTargets.count)
            {
                w = &FixedArray<Graphics::RenderTarget *>::s_default;
            }
            else
            {
                w = s_boundTargets.Data() + slot;
            }
            *w = view;
            lock.Unlock();
            if (view != 0)
            {
                drv->SetRenderTargetTexture(view, slot, 1, 1);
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
        if (*s_boundTargets.At(i) != 0 && release != 0)
        {
            (*s_boundTargets.At(i))->MarkUnbound();
        }
        Graphics::RenderTarget **p = s_boundTargets.At(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}

namespace Renderer
{
// FUNCTION: 0x00455F50
void FrameBufferEffects::ForgetBoundTarget(Graphics::RenderTarget *target)
{
    Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
    unsigned int i = 0;
    Graphics::RenderTarget **p = ::Renderer::s_boundTargets.Data();
    Graphics::RenderTarget **base = ::Renderer::s_boundTargets.Data();
    for (; i < 5; ++i, ++p)
    {
        Graphics::RenderTarget **cur = &FixedArray<Graphics::RenderTarget *>::s_default;
        if (i < ::Renderer::s_boundTargets.count)
        {
            cur = p;
        }
        if (*cur == target)
        {
            Graphics::RenderTarget **out;
            if (i >= ::Renderer::s_boundTargets.count)
            {
                out = &FixedArray<Graphics::RenderTarget *>::s_default;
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
void ::Renderer::FrameBufferEffects::DrawFilterQuad(FrameBufferFilter *filter, Graphics::MaterialSemantic *semantic)
{
    static Graphics::Batch *s_overrideQuad;
    static unsigned char s_keepOverrideQuad;
    if (filter != 0)
    {
        if (semantic != 0)
        {
            if (semantic->GetTechnique() != 0)
            {
                if (filter->enabled != 0)
                {
                    Graphics::Batch *quad = s_overrideQuad;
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
Multithreading::SynchSafePointer<Graphics::Texture> *GetColorCurveTextureRef()
{
    Multithreading::SynchSafePointer<Graphics::Texture> *p = &g_defaultColorCurveTexture;
    if (g_areaColorCurveTexture.target != 0)
    {
        p = &g_areaColorCurveTexture;
    }
    return p;
}
} // namespace Renderer

// FUNCTION: 0x00456140
const wchar_t *Gff4::ReadStringPtrAt(void *base, int offset)
{
    const char *data = static_cast<const char *>(base);
    unsigned int textOffset;
    memcpy(&textOffset, data + offset, sizeof(textOffset));
    if (textOffset != ~0u)
    {
        return StructReader::ListPointer::EntriesAt<wchar_t>(data, textOffset);
    }
    return L"";
}

// FUNCTION: 0x00456160 std::_Med3<Renderer::FrameBufferEffect **,FrameBufferEffectLayerLess>
// FUNCTION: 0x004561C0 std::_Adjust_heap<Renderer::FrameBufferEffect **,int,Renderer::FrameBufferEffect *,FrameBufferEffectLayerLess>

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
        if (begin == 0 || i >= static_cast<unsigned>(end - begin))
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
// FUNCTION: 0x00AD53F0 `Math::PointUA4f::GetOrigin'::`2'::`dynamic atexit destructor for 's_vector''

// FUNCTION: 0x00456370 Gff4::StructReader::ReadStringPtr

// FUNCTION: 0x00456400 std::_Median<Renderer::FrameBufferEffect **,FrameBufferEffectLayerLess>
// FUNCTION: 0x004564B0 std::_Make_heap<Renderer::FrameBufferEffect **,int,Renderer::FrameBufferEffect *,FrameBufferEffectLayerLess>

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
        scaleX = static_cast<float>(static_cast<unsigned>(targetWidth)) / rt->GetWidth();
        scaleY = static_cast<float>(static_cast<unsigned>(targetHeight)) / g_mainRenderTarget->GetHeight();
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
const wchar_t *Gff4::StructReader::ReadStringById(unsigned int id, const wchar_t **defaultString)
{
    Gff4::TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    return ReadStringPtr(f, defaultString);
}

// FUNCTION: 0x00456780 std::_Unguarded_partition<Renderer::FrameBufferEffect **,FrameBufferEffectLayerLess>
// FUNCTION: 0x00456900 std::_Insertion_sort<Renderer::FrameBufferEffect **,FrameBufferEffectLayerLess>

// FUNCTION: 0x00456990
inline Gff4::ListReader *Gff4::StructReader::ReadList(ListReader *out, Field *field)
{
    if (field != 0)
    {
        int idx;
        memcpy(&idx, dataPtr + field->offset, sizeof(idx));
        if (idx != -1)
        {
            unsigned int count = static_cast<unsigned short>(field->typeWord);
            FileHeader *img = image;
            unsigned int size = imageSize;
            out->base = img->Data() + idx;
            out->elementType = count;
            out->image = img;
            out->imageSize = size;
            return out;
        }
    }
    out->base = 0;
    out->image = 0;
    out->imageSize = 0;
    out->elementType = -1;
    return out;
}

// FUNCTION: 0x004569F0
void __cdecl Renderer::Renderer::CreateMainRenderTarget(unsigned int size)
{
    Graphics::GetSubmitDriver()->DestroyRenderTarget(g_mainRenderTarget);
    Graphics::RenderTarget *t = FrameBufferEffects::s_driver->CreateBackBufferRenderTarget(0, (size << 16) | 2);
    g_mainRenderTarget = t;
    if (g_mainRenderTarget != 0)
    {
        g_mainRenderTarget->widthScale = 1.0f;
        g_mainRenderTarget->heightScale = 1.0f;
        ReleaseRenderTargets(0);
        FrameBufferEffects::OnResize(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                                     g_mainRenderTarget->GetWidth(), g_mainRenderTarget->GetHeight(), 1);
    }
}

// FUNCTION: 0x00456A80 std::_Tree<std::_Tmap_traits<ECBase::ECString,Multithreading::SynchSafePointer<Graphics::Texture> > >::_Lbound

// FUNCTION: 0x00456B40
Gff4::ListReader *Gff4::StructReader::ReadListById(ListReader *out, unsigned int fieldId)
{
    Gff4::TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    ReadList(out, f);
    return out;
}

namespace Gff4
{
// FUNCTION: 0x00456B80
float ValueRef::ReadFloat()
{
    const char *data = image->Data();
    return *(const float *)(data + offset);
}

// FUNCTION: 0x00456B90
Math::Vector4f ValueRef::ReadVector4()
{
    const char *data = image->Data();
    return *(const Math::Vector4f *)(data + offset);
}
} // namespace Gff4

// FUNCTION: 0x00456BC0 std::_Sort_heap<Renderer::FrameBufferEffect **,FrameBufferEffectLayerLess>

// FUNCTION: 0x00456C10
void ::Renderer::FrameBufferEffects::SendEvent(int event)
{
    if (enabled == 0)
    {
        return;
    }
    FrameBufferEffect **cur = effects.RawFirst();
    int n = 0;
    if (cur != 0)
    {
        n = effects.RawLast() - cur;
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
    unsigned int count = effects.RawFirst() == 0 ? 0 : effects.RawLast() - effects.RawFirst();
    unsigned char on = g_frameEffectsEnabled;
    for (unsigned int i = 0; i < count; ++i)
    {
        FrameBufferEffect *e = begin[i];
        if (on != 0 || e->availability88 != 0)
        {
            e->Run(event);
        }
    }
}

// FUNCTION: 0x00456CA0
::Renderer::FrameBufferEffect * ::Renderer::FrameBufferEffects::Find(const ECBase::ECString &name)
{
    unsigned count = Size();
    FrameBufferEffect **arr = Data();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ECBase::ECString *s = &arr[i]->name;
            if (s->EqualsNoCase(name))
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
    Graphics::GraphicsDriver *drv = D3DDriver::GetCurrentDriver();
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
        drv->Clear(res->clearFlags);
        target->flags &= ~0x100u;
    }
    drv->SetRenderTargetTexture(g_mainRenderTarget, 0, 1, 1);
    Graphics::RenderTarget **slot = &FixedArray<Graphics::RenderTarget *>::s_default;
    if (::Renderer::s_boundTargets.count > 0)
    {
        slot = ::Renderer::s_boundTargets.Data();
    }
    *slot = g_mainRenderTarget;
    drv->SetClearColor(c.r, c.g, c.b, c.a);
}

namespace Renderer
{
// FUNCTION: 0x00456E60
FrameBufferEffect *__cdecl FindFrameBufferEffect(const ECBase::ECString &name)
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
            Graphics::ICamera *node = s->GetCamera();
            ::Renderer::ICameraInternal *cam = ::Renderer::ResolveCamera(node);
            if (cam != 0)
            {
                cam->ApplyViewport();
            }
        }
    }
    g_loadedFrameBufferEffects.SendEvent(event);
    if (g_currentFrameBufferEffects != 0)
    {
        g_currentFrameBufferEffects->SendEvent(event);
    }
    g_screenFrameBufferEffects.SendEvent(event);
}

// FUNCTION: 0x00456EE0
void ::Renderer::FrameBufferEffects::BlendValuesFrom(FrameBufferEffects *other, float t)
{
    if (other == 0)
    {
        return;
    }
    FrameBufferEffects *o = other;
    FrameBufferEffects *self = this;
    FrameBufferEffect **first = self->effects.RawFirst();
    unsigned count = (first == 0) ? 0 : self->effects.RawLast() - first;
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
        FrameBufferEffect *found = o->Find(e->name);
        if (found != 0)
        {
            f[i]->BlendFrom(found, t);
        }
    }
}

namespace Renderer
{
// FUNCTION: 0x00456F70
void FrameBufferEffects::RemoveAutoClearTarget(FBRenderTargetResource *target)
{
    g_autoClearResources.RemoveValue(target);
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

// FUNCTION: 0x00456F80 std::_Tree<std::_Tmap_traits<ECBase::ECString,Multithreading::SynchSafePointer<Graphics::Texture> > >::find
// FUNCTION: 0x00457000 std::pair<ECBase::ECString const,Multithreading::SynchSafePointer<Graphics::Texture> >::~pair

// FUNCTION: 0x00457060 std::_Sort<Renderer::FrameBufferEffect * *,int>

// FUNCTION: 0x00457150
bool __cdecl Renderer::FBEclipseResource::IsRegistered(ECBase::ECString *key)
{
    return s_sharedTargets.map.find(*key) != s_sharedTargets.map.end();
}

// FUNCTION: 0x00457250
void ::Renderer::FrameBufferEffects::Sort()
{
    std::sort(effects.begin(), effects.end(), FrameBufferEffectLayerLess());
}

// FUNCTION: 0x004572A0 ECBase::ECDynArray<Renderer::FrameBufferEffect *>::ReserveIfAboveSize

// FUNCTION: 0x004572D0
::Renderer::FrameBufferEffects::FrameBufferEffects(unsigned int reserve) : effects(0)
{
    enabled = 1;
    effects.ReserveIfAboveSize(reserve);
}

// FUNCTION: 0x00457330
unsigned int ::Renderer::FrameBufferEffects::LoadAndAdd(const ECBase::ECString &name, bool enabled)
{
    ECBase::ECDynArray< ::Renderer::FrameBufferEffect *> local(0);
    unsigned int count = LoadFrameBufferEffects(name, &local);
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
void FrameBufferEffects::Add(FrameBufferEffect *effect, unsigned char sort)
{
    if (effect != 0)
    {
        effects.push_back(effect);
        if (sort != 0)
        {
            Sort();
        }
    }
}

// FUNCTION: 0x00457430
void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *loadedEffects)
{
    ECBase::ECDynArray<FrameBufferEffect *> *const &effects = loadedEffects;
    bool handled = request->owner == 0;
    const unsigned count = effects->size();
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *effect = (*effects)[i];
        FrameBufferEffect *loaded = FindFrameBufferEffect(effect->name);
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

        if (!handled && request->effect.EqualsNoCase(effect->name))
        {
            handled = true;
            FrameBufferEffect *dependency = effect;
            AddUnique(&request->owner->requirements, dependency);
            FrameBufferEffect *owner = request->owner;
            AddUnique(&effect->dependents, owner);
        }
    }

    if (count != 0)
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
void Renderer::AddClearedResource(FBRenderTargetResource *effect)
{
    g_autoClearResources.push_back(effect);
}

// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if (FrameBufferEffects::s_fullScreenQuad == 0)
    {
        float vertices[20];
        GraphicsStructures::VertexElement declaration[3];
        declaration[0].type = 2;
        declaration[0].usage = 0;
        declaration[0].method = 0;
        declaration[0].offset = 0;
        declaration[0].stream = 0;
        declaration[0].usageIndex = 0;
        declaration[1].type = 1;
        declaration[1].usage = 5;
        declaration[1].offset = 0xc;
        declaration[1].method = 0;
        declaration[1].stream = 0;
        declaration[1].usageIndex = 0;
        declaration[2].stream = -1;

        DisplaySettings display = FrameBufferEffects::s_driver->GetDisplaySettings();
        float width = static_cast<unsigned>(display.width);
        float halfTexelX = 0.5f / width;
        float height = static_cast<unsigned>(display.height);
        float halfTexelY = 0.5f / height;
        vertices[0] = -(1.0f / width + 1.0f);
        vertices[1] = 1.0f / height + 1.0f;
        vertices[2] = 0.0f;
        vertices[3] = halfTexelX;
        vertices[4] = halfTexelY;
        vertices[5] = -(1.0f / width + 1.0f);
        vertices[6] = -(1.0f / height + 1.0f);
        vertices[7] = 0.0f;
        vertices[8] = halfTexelX;
        vertices[9] = halfTexelY + 1.0f;
        vertices[10] = 1.0f / width + 1.0f;
        vertices[11] = 1.0f / height + 1.0f;
        vertices[12] = 0.0f;
        vertices[13] = halfTexelX + 1.0f;
        vertices[14] = halfTexelY;
        vertices[15] = 1.0f / width + 1.0f;
        vertices[16] = -(1.0f / height + 1.0f);
        vertices[17] = 0.0f;
        vertices[18] = halfTexelX + 1.0f;
        vertices[19] = halfTexelY + 1.0f;

        FrameBufferEffects::s_fullScreenQuadVertexBuffer =
            FrameBufferEffects::s_driver->CreateVertexStream(vertices, sizeof(vertices), 2, 1, false, false);

        ECBase::ECDynArray<VertexStreamEntry> streams(0);
        VertexStreamEntry binding;
        binding.stream = FrameBufferEffects::s_fullScreenQuadVertexBuffer;
        binding.byteOffset = 0;
        binding.offset = 0;
        binding.stride = 20;
        streams.push_back(binding);

        FrameBufferEffects::s_fullScreenQuad =
            FrameBufferEffects::s_driver->CreateBatch(&streams, 4, 1, 0, declaration, 0);
    }
}

// FUNCTION: 0x00457DF0
Renderer::FrameBufferEffect *Renderer::LoadFBEffectFromGFF(Gff4::StructReader *reader)
{
    FrameBufferEffect *effect = 0;
    unsigned int typeWord;
    unsigned int type;
    Gff4::TemplateView fileNameView;

    const wchar_t *fileNameText;
    {
        const wchar_t *defaultName = 0;
        Gff4::Field *fileNameField = reader->GetTemplateView(&fileNameView)->FindFieldById(0x1590);
        fileNameText = reader->ReadStringPtr(fileNameField, &defaultName);
    }
    ECBase::ECString fileName(fileNameText);
    const wchar_t *effectNameText;
    {
        const wchar_t *defaultName = 0;
        Gff4::Field *effectNameField;
        {
            Gff4::TemplateView view;
            effectNameField = reader->GetTemplateView(&view)->FindFieldById(0x1591);
        }
        effectNameText = reader->ReadStringPtr(effectNameField, &defaultName);
    }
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
                unsigned int index = 0;
                if (elementCount > 0)
                {
                    const wchar_t *noString = 0;
                    do
                    {
                        Gff4::StructReader element = list.GetStructElement(index);
                        Gff4::TemplateView nameView;
                        field = element.GetTemplateView(&nameView)->FindFieldById(0x1593);
                        const wchar_t *name = element.ReadStringPtr(field, &noString);
                        resourceName.Assign(name);
                        FrameBufferResource *resource = effect->FindResource(&resourceName);
                        if (resource != 0)
                        {
                            Gff4::TemplateView valueView;
                            field = element.GetTemplateView(&valueView)->FindFieldById(0x1594);
                            type = *element.GetFieldTypeWord(&typeWord, field);
                            unsigned int raw = element.GetFieldRawDword(field);
                            Gff4::FileHeader *image = element.image;
                            unsigned int imageSize = element.imageSize;
                            value.offset = raw;
                            int kind = resource->kind;
                            value.image = image;
                            value.imageSize = imageSize;
                            value.type = type;
                            switch (kind)
                            {
                            case 3:
                                static_cast<FBFloat32Resource *>(resource)->SetValue(value.ReadFloat());
                                break;
                            case 4: {
                                Math::VectorUA4f v(value.ReadVector4());
                                static_cast<FBVector4fResource *>(resource)->value = v;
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
void __cdecl Renderer::LoadFBEffectFileByName(ECBase::ECString *fileName)
{
    bool isDefault = fileName->operator==(g_emptyString);
    ECBase::ECString copy(isDefault ? (const ECBase::ECString &)ECBase::ECString(L"da_init") : *fileName);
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
    unsigned int size = resource->Size();
    void *data = resource->Data();
    Gff4::ImageView view(data, size);
    if (data != 0 && size > 0x1c && view.data->magic == 0x20464647 && view.data->version == 0x302e3456)
    {
        Gff4::StructReader reader;
        view.GetRootStructReader(&reader);
        Gff4::Field *effectField = reader.GetTemplateView().FindFieldById(0xbcf);
        if (effectField != 0)
        {
            Gff4::StructReader effectReader = reader.GetStructField(effectField);
            FrameBufferEffect *effect = ::Renderer::LoadFBEffectFromGFF(&effectReader);
            if (effect != 0)
            {
                effect->SetEnabled(true);
                manager->Add(effect, 1);
            }
        }
        else
        {
            Gff4::ListReader list;
            Gff4::Field *listField = reader.GetTemplateView().FindFieldById(0xbd2);
            if (listField != 0)
            {
                int listOffset;
                memcpy(&listOffset, reader.dataPtr + listField->offset, sizeof(listOffset));
                if (listOffset != -1)
                {
                    SetList(list, reader.image->Data() + listOffset, reader.image, reader.imageSize,
                            static_cast<unsigned short>(listField->typeWord));
                    if (list.first != 0)
                    {
                        unsigned int count = *list.first;
                        unsigned int i = 0;
                        if (count > 0)
                        {
                            do
                            {
                                Gff4::StructReader element = list.GetStructElement(i);
                                FrameBufferEffect *effect = ::Renderer::LoadFBEffectFromGFF(&element);
                                if (effect != 0)
                                {
                                    effect->SetEnabled(true);
                                    manager->Add(effect, 0);
                                }
                                i++;
                            } while (i < count);
                        }
                        manager->Sort();
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00458420 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::operator=
template Multithreading::SynchSafePointer<GraphicsStructures::Morph> &Multithreading::SynchSafePointer<
    GraphicsStructures::Morph>::operator=(GraphicsStructures::Morph *);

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
    memcpy(&autoClearColor.color, &o, sizeof(autoClearColor.color));
    clearFlags = 1;
    InitFields();
}

// FUNCTION: 0x00458700 Renderer::FBRenderTargetResource::`scalar deleting destructor'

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
        delete s_preallocatedResources;
        s_preallocatedResources = 0;
    }
    if (s_fullScreenQuad != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyBatch(s_fullScreenQuad);
        s_fullScreenQuad = 0;
    }
    if (s_fullScreenQuadVertexBuffer != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
        drv->DestroyStream(s_fullScreenQuadVertexBuffer);
        s_fullScreenQuadVertexBuffer = 0;
    }
    g_loadedFrameBufferEffects.DeleteAll();
    ECBase::ECDynArray<FBEffectRequest *> *p = ::Renderer::s_pendingFBEffectRequests;
    delete p;
    ::Renderer::s_sharedTargets.map.clear();
    g_loadedFrameBufferEffects.DeleteAll();
    g_screenFrameBufferEffects.DeleteAll();
    ::Renderer::g_areaColorCurveTexture = 0;
    ::Renderer::g_defaultColorCurveTexture = 0;
    s_started = 0;
    g_frameEffectsEnabled = 0;
}

// FUNCTION: 0x00458850
void ::Renderer::FrameBufferEffects::CreatePreallocatedResource()
{
    s_preallocatedResources = new FBRenderTargetResource *;
    int width = g_mainRenderTarget->GetWidth();
    int height = g_mainRenderTarget->GetHeight();
    FBRenderTargetResource *resource =
        new FBRenderTargetResource(static_cast<const ECBase::ECString &>(L"PreallocatedResource"));
    resource->width = width;
    resource->height = height;
    resource->SetFormat(3);
    if (resource->Create())
    {
        *s_preallocatedResources = resource;
        resource->SetTextureParam8(1.0f);
        resource->SetTextureParamC(1.0f);
        return;
    }
    delete resource;
    *s_preallocatedResources = 0;
}

namespace Renderer
{
// FUNCTION: 0x00458990
void FrameBufferEffects::SetAreaColorCurve(ECBase::ECString *name)
{
    g_areaColorCurveTexture = TexManager::TextureManager::Get()->Load(*name, 1, 0);
}

// FUNCTION: 0x00458A10
void FrameBufferEffects::ClearAreaColorCurve(void)
{
    g_areaColorCurveTexture = 0;
}
} // namespace Renderer

// FUNCTION: 0x00458A20 WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >::~WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> >

// FUNCTION: 0x00458AB0 std::pair<ECBase::ECString const,Multithreading::SynchSafePointer<Graphics::Texture> >::pair

// FUNCTION: 0x00458B10
void ::Renderer::FrameBufferEffects::Startup(Graphics::GraphicsDriver *device, ECBase::ECString *initialEffects)
{
    if (s_started == 0)
    {
        s_driver = device;
        g_renderTargetMutex.Lock(-1);
        s_boundTargets.Resize(5);
        Graphics::RenderTarget **slot =
            s_boundTargets.count <= 0 ? &FixedArray<Graphics::RenderTarget *>::s_default : s_boundTargets.Data();
        *slot = 0;
        slot = s_boundTargets.count <= 1 ? &FixedArray<Graphics::RenderTarget *>::s_default : s_boundTargets.Data() + 1;
        *slot = 0;
        slot = s_boundTargets.count <= 2 ? &FixedArray<Graphics::RenderTarget *>::s_default : s_boundTargets.Data() + 2;
        *slot = 0;
        slot = s_boundTargets.count <= 3 ? &FixedArray<Graphics::RenderTarget *>::s_default : s_boundTargets.Data() + 3;
        *slot = 0;
        slot = s_boundTargets.count <= 4 ? &FixedArray<Graphics::RenderTarget *>::s_default : s_boundTargets.Data() + 4;
        *slot = 0;
        g_renderTargetMutex.Unlock();

        g_mainRenderTarget = s_driver->CreateBackBufferRenderTarget(0, 1);
        g_mainRenderTarget->widthScale = 1.0f;
        g_mainRenderTarget->heightScale = 1.0f;

        CreatePreallocatedResource();
        s_pendingFBEffectRequests = new ECBase::ECDynArray<FBEffectRequest *>(0);

        CreateFullScreenQuad();

        SmartData::TokenManager::Get()->RegisterToken(L"FrameBuffer", &s_smartObject);

        LoadFBEffectFileByName(initialEffects);
        g_defaultColorCurveTexture =
            TexManager::TextureManager::Get()->Load(static_cast<const ECBase::ECString &>(L"da_defaultcc"), 1, 0);
        s_started = 1;
        g_frameEffectsEnabled = 1;
    }
}

namespace Renderer
{
// FUNCTION: 0x00458D60 std::map<ECBase::ECString,Multithreading::SynchSafePointer<Graphics::Texture> >::operator[]

// FUNCTION: 0x00458E50
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<Graphics::Texture> *handle)
{
    if (handle->target != 0)
    {
        Multithreading::SynchSafePointer<Graphics::Texture> &entry = s_sharedTargets.map[name];
        entry = *handle;
    }
}

// FUNCTION: 0x00458E80
Multithreading::SynchSafePointer<Graphics::Texture> *__cdecl GetSharedTarget(ECBase::ECString *name)
{
    return &s_sharedTargets.map[*name];
}
} // namespace Renderer
