#include "ECBase/ECString.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/FrameBufferFilter.h"
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/FrameBufferResource.h"
#include <algorithm>
#include "Renderer/FrameBufferEffects.h"
#include "TexManager/TextureManager.h"
#include "SmartData/TokenManager.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/FBRenderTargetResource.h"

template <> ECBase::ECDynArray<Renderer::VertexStreamEntry>::ECDynArray(unsigned int);
template <> void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

typedef std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > SharedTargetMap;
template <> Multithreading::SynchSafePointer<int> &SharedTargetMap::operator[](const ECBase::ECString &name);

template <>
void std::_Sort<Renderer::FrameBufferEffect **, int, int>(Renderer::FrameBufferEffect **,
                                                          Renderer::FrameBufferEffect **, int, int);
#include "Graphics/MaterialObjectInstance.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"
#include "Resources.h"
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

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int index);
}

// FUNCTION: 0x00455AC0
void *__cdecl Renderer::GetPreallocatedResource(int index)
{
    void *r = 0;
    if (index > 0 && (unsigned)index <= 1)
        r = ::Renderer::FrameBufferEffects::s_preallocatedResources[index - 1];
    return r;
}

// From
// src/Rendering/0x00455F50_Renderer_FrameBufferEffects_ForgetBoundTarget.cpp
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

} // namespace Renderer

// From src/Rendering/0x00456040_Renderer_FrameBufferEffects_DrawFilterQuad.cpp
// FUNCTION: 0x00456040
void ::Renderer::FrameBufferEffects::DrawFilterQuad(void *filterP, void *semanticP)
{
    static void *s_overrideQuad;
    static unsigned char s_keepOverrideQuad;
    static int s_renderContext;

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
                    filter->material->Render(quad, &s_renderContext, reinterpret_cast<void *>(1));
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

// From src/Rendering/0x00456590_Renderer_FrameBufferEffects_OnResize.cpp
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

// From src/Rendering/0x00456C10_Renderer_FrameBufferEffects_SendEvent.cpp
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

// From src/Rendering/0x00456CA0_Renderer_FrameBufferEffects_Find.cpp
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
            if (s->EqualsNoCase(name))
                return arr[i];
            i = i + 1;
        } while (i < count);
    }
    return 0;
}

// From src/Rendering/0x00456D20_Renderer_FrameBufferEffects_ClearTargets.cpp
// FUNCTION: 0x00456D20
void ::Renderer::FrameBufferEffects::ClearTargets()
{
    void **begin;
    void **end;
    g_autoClearResources.GetRange(&begin, &end);
    Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
    ::Renderer::ClearColor c;
    c.r = 0.0f;
    c.g = 0.0f;
    c.b = 0.0f;
    c.a = 0.0f;
    drv->GetClearColor(&c.r, &c.g, &c.b, &c.a);
    for (void **it = begin; it < end; ++it)
    {
        FBRenderTargetResource *res = static_cast<FBRenderTargetResource *>(*it);
        Graphics::RenderTarget *target = res->renderTarget;
        drv->SetRenderTargetTexture(target, 0, 1, 1);
        ::Renderer::ClearColor cc = reinterpret_cast<const FrameBufferResource *>(res)->GetClearColor();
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

// From src/Rendering/0x00456E70_Renderer_FrameBufferEffects_TriggerEvent.cpp
// FUNCTION: 0x00456E70
void ::Renderer::FrameBufferEffects::TriggerEvent(int event)
{
    if (event == 2 && g_graphics != 0)
    {
        Stub *s = (Stub *)g_graphics->GetCurrentScene();
        if (s != 0)
        {
            void *node = s->GetDword_0xC0();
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

// From src/Rendering/0x00456EE0_Renderer_FrameBufferEffects_BlendValuesFrom.cpp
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

// From
// src/Rendering/0x00456F70_Renderer_FrameBufferEffects_RemoveAutoClearTarget.cpp
namespace Renderer
{
// FUNCTION: 0x00456F70
void FrameBufferEffects::RemoveAutoClearTarget(void *target)
{
    g_autoClearResources.RemoveValue(target);
}

} // namespace Renderer

// From src/Rendering/0x00457250_Renderer_FrameBufferEffects_Sort.cpp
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
    std::_Sort(firstp, lastp, (int)(lastp - firstp), flag.i);
}

// From
// src/Rendering/0x004572D0_Renderer_FrameBufferEffects_FrameBufferEffects.cpp
// FUNCTION: 0x004572D0
::Renderer::FrameBufferEffects::FrameBufferEffects(unsigned int reserve) : effects(0)
{
    enabled = 1;
    effects.ReserveIfAboveSize(reserve);
}

// From src/Rendering/0x00457330_Renderer_FrameBufferEffects_LoadAndAdd.cpp
// FUNCTION: 0x00457330
unsigned int ::Renderer::FrameBufferEffects::LoadAndAdd(void *name, bool enabled)
{
    ECBase::ECDynArray< ::Renderer::FrameBufferEffect *> local(0);
    unsigned int count = LoadFrameBufferEffects(name, &local);
    if (count != 0)
    {
        bool en = enabled;
        for (unsigned int i = 0; i < count; ++i)
        {
            name = *local.GetOrDefault(i);
            if (name != 0)
            {
                ((::Renderer::FrameBufferEffect *)name)->SetEnabled(en);
                reinterpret_cast<std::vector<void *> *>(&effects)->push_back(name);
            }
        }
        Sort();
    }
    return count;
}

// From src/Rendering/0x00457400_Renderer_FrameBufferEffects_Add.cpp
namespace Renderer
{
// FUNCTION: 0x00457400
void FrameBufferEffects::Add(void *effect, unsigned char sort)
{
    if (effect != 0)
    {
        reinterpret_cast<std::vector<void *> *>(&effects)->push_back(effect);
        if (sort != 0)
        {
            Sort();
        }
    }
}

} // namespace Renderer

// From src/Rendering/0x00457860_Renderer_FrameBufferEffects_DeleteAll.cpp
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
    ((ECBase::ECDynArray<unsigned int> *)this)->Clear(false);
}

// From
// src/Rendering/0x00458260_Renderer_FrameBufferEffects_FrameBufferEffects.cpp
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
        binding.unk8 = 0;
        binding.offset = 0;
        binding.stride = 20;
        streams.push_back(binding);

        FrameBufferEffects::s_fullScreenQuad = FrameBufferEffects::s_driver->CreateBatch(&streams, 4, 1, 0, elems, 0);
    }
}

namespace Renderer
{
// FUNCTION: 0x00458260
FrameBufferEffects::~FrameBufferEffects()
{
    DeleteAll();
}

} // namespace Renderer

// From src/Rendering/0x004582B0_Renderer_FrameBufferEffects_LoadFile.cpp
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
        Gff4::ListReader list;
        Gff4::StructReader elem;
        Gff4::Field *f = reader.GetTemplateView(&elem)->FindFieldById(0xbcf);
        if (f != 0)
        {
            reader.GetStructField(&list, f);
            FrameBufferEffect *p = ::Renderer::LoadFBEffectFromGFF(&list);
            if (p != 0)
            {
                ((::Renderer::FrameBufferEffect *)p)->SetEnabled(true);
                ((FrameBufferEffects *)manager)->Add(p, 1);
            }
        }
        else
        {
            Gff4::Field *g = reader.GetTemplateView(&elem)->FindFieldById(0xbd2);
            if (g != 0)
            {
                int idx = *(int *)(reader.dataPtr + g->unk08);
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
                                (list.*reinterpret_cast<Gff4::StructReader *(Gff4::ListReader::*)(Gff4::StructReader *,
                                                                                                  unsigned int)>(
                                           &Gff4::ListReader::GetStructElement))(&elem, i);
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

// From src/Rendering/0x00458720_Renderer_FrameBufferEffects_Shutdown.cpp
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
    ECBase::ECDynArray<unsigned int> *p = ::Renderer::s_pendingFBEffectRequests;
    delete p;
    ::Renderer::s_sharedTargets.clear();
    g_loadedFrameBufferEffects.DeleteAll();
    g_screenFrameBufferEffects.DeleteAll();
    ::Renderer::g_areaColorCurveTexture = static_cast<void *>(0);
    ::Renderer::g_defaultColorCurveTexture = static_cast<void *>(0);
    s_started = 0;
    g_frameEffectsEnabled = 0;
}

// From
// src/Rendering/0x00458850_Renderer_FrameBufferEffects_CreatePreallocatedResource.cpp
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

// From
// src/Rendering/0x00458990_Renderer_FrameBufferEffects_SetAreaColorCurve.cpp
namespace Renderer
{
// FUNCTION: 0x00458990
void FrameBufferEffects::SetAreaColorCurve(void *name)
{
    g_areaColorCurveTexture.operator=(TexManager::TextureManager::Get()->Load(name, 1, 0));
}

} // namespace Renderer

// From
// src/Rendering/0x00458A10_Renderer_FrameBufferEffects_ClearAreaColorCurve.cpp
namespace Renderer
{
// FUNCTION: 0x00458A10
void FrameBufferEffects::ClearAreaColorCurve(void)
{
    g_areaColorCurveTexture = static_cast<void *>(0);
}

} // namespace Renderer

// From src/Rendering/0x00458B10_Renderer_FrameBufferEffects_Startup.cpp
// The names reach their callees as const ECString& temporaries (a named local
// adds a /GS buffer cookie).
static __forceinline void RegisterTokenObject(const ECBase::ECString &name, void *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RegisterToken(name, static_cast<SmartData::SmartObject *>(object));
}

// FUNCTION: 0x00458B10
void ::Renderer::FrameBufferEffects::Startup(void *device, void *initialEffects)
{
    static int s_smartObject;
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
        s_pendingFBEffectRequests = new ECBase::ECDynArray<unsigned int>(0);

        CreateFullScreenQuad();

        RegisterTokenObject(L"FrameBuffer", &s_smartObject);

        LoadFBEffectFileByName(initialEffects);
        g_defaultColorCurveTexture = TexManager::TextureManager::Get()->Load(
            const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"da_defaultcc")), 1, 0);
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
        Multithreading::SynchSafePointer<int> &entry = s_sharedTargets[name];
        entry = *handle;
    }
}

// FUNCTION: 0x00458E80
Multithreading::SynchSafePointer<int> &GetSharedTarget(const ECBase::ECString &name)
{
    return s_sharedTargets[name];
}

} // namespace Renderer

unsigned char Renderer::g_effectPassFlag = 1;
Graphics::GraphicsDriver *Renderer::FrameBufferEffects::s_driver;
void *Renderer::FrameBufferEffects::s_fullScreenQuad;
unsigned char Renderer::FrameBufferEffects::s_started;
void *Renderer::FrameBufferEffects::s_fullScreenQuadVertexBuffer;
Renderer::FBRenderTargetResource **Renderer::FrameBufferEffects::s_preallocatedResources;
ECBase::ECDynArray<unsigned int> *Renderer::s_pendingFBEffectRequests;

Renderer::FrameBufferEffects g_loadedFrameBufferEffects(3);
Renderer::FrameBufferEffects g_screenFrameBufferEffects(3);
ECBase::ECDynArray<void *> g_autoClearResources(0);
