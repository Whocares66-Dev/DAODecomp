// The original translation unit of the object 0x0045ED90..0x00461990 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#define FBICopyBackbufferToTarget(target) FBICopyBackbufferToTarget(target) throw()
#define FBICopyTargetToTarget(...) FBICopyTargetToTarget(__VA_ARGS__) throw()
#define FBIAssignFloat32ToResource(resource, value) FBIAssignFloat32ToResource(resource, value) throw()
#include "VC8StringOperations.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FrameBufferFilter.h"

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

extern "C" double __cdecl _wtof(const wchar_t *s);

int __cdecl swscanf(const wchar_t *buffer, const wchar_t *format, ...);

namespace Renderer
{
extern float g_effectDeltaTime;

}

#include "Renderer/FBVector4fResource.h"
#include "Math/VectorUA4f.h"

inline void *operator new(unsigned, int *p)
{
    return p;
}

#include "Renderer/FBEclipseResource.h"
#include <math.h>
#include <map>
#include "Graphics/GraphicsDriver.h"
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Renderer
{
extern WStringMap<Multithreading::SynchSafePointer<int> > s_sharedTargets;

}

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_sceneFocalPlane;

#include "FloatRamp.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FBRenderTargetResource.h"

// The first derived field is at +0x2C in the resource constructors.
typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];

#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/SubmissionQueueProgram.h"
#include <wchar.h>
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "MaterialObjectRef.h"
#include "Graphics/RenderTarget.h"
#include <windows.h>
#include <sstream>
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "Math/PointUA4f.h"
#include "WideStringStream.h"
#include <xutility>
#include <new>
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBICopyBackbufferToTarget.h"
#include "Renderer/FBTextureResource.h"
#include "TexManager/TextureManager.h"
#include "Renderer/Renderer.h"
#include "Renderer/FrameBufferEffects.h"
#include <stdlib.h>
#include <ctype.h>
#include "ECBase/ECString.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/IFBGenericSurfaceResource.h"
#include "Renderer/FBEffectRequest.h"
#include "Renderer/FBIBindBackBuffer.h"
#include "Renderer/FBIBindTarget.h"
#include "ECBase/ECDynArrayOps.h"

extern int g_graphicsDetailLevel;

extern void *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;

typedef ResourceMap::_Mybase ResourceTree;

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

#include "Renderer/FBIAssignFloat32ToResource.h"
#undef FBIAssignFloat32ToResource

extern ECBase::ECString g_emptyString;

namespace Renderer
{
struct DumpQuad
{
    int a, b, c, d;
};

class DumpDevice
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *buf, int two, DumpQuad q, int zero);
};

} // namespace Renderer

extern void _invalid_parameter_noinfo();

// The original passes the left operand in ECX and the return buffer on the stack.
// A VC8 single-inheritance member pointer expresses that convention.
template <class T> struct LinkedStringOperation
{
    typedef std::wstring(__cdecl *Function)(const std::wstring &, T);
    typedef std::wstring (std::wstring::*Member)(T) const;

    static __forceinline Member Bind(Function operation)
    {
        union {
            Function function;
            Member member;
        } entry;
        entry.function = operation;
        return entry.member;
    }
};

namespace Renderer
{
void *__cdecl GetSharedTarget(void *name);

}

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

#undef FindResource

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)
#undef FBICopyBackbufferToTarget
#include "Renderer/FBICopyTargetToTarget.h"
#undef FBICopyTargetToTarget
#include "Renderer/FBBackbufferResource.h"

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int);

static __forceinline FrameBufferResource *ResolveTarget(FrameBufferResource *r)
{
    switch (r->kind)
    {
    case 0:
        return r;
    case 1: {
        register int index = ((FBBackbufferResource *)r)->sizeClass;
        return (FrameBufferResource *)GetPreallocatedResource(index);
    }
    default:
        return 0;
    }
}

bool __cdecl FBParseCopy(FrameBufferFilter *, FrameBufferEffect *);

} // namespace Renderer

// From src/Rendering/0x0045ED90_Renderer_FBFloat32Resource_SetValue.cpp
// FUNCTION: 0x0045ED90
void Renderer::FBFloat32Resource::SetValue(float v)
{
    value = v;
    ramp.Stop();
    dirty = true;
}

// From src/Rendering/0x0045EDB0_Renderer_FBFloat32Resource_GetValue.cpp
// FUNCTION: 0x0045EDB0
float Renderer::FBFloat32Resource::GetValue()
{
    if (ramp.active)
        return ramp.current;
    return value;
}

// From src/Rendering/0x0045EDC0_Renderer_FBFloat32Resource_BlendFrom.cpp
// FUNCTION: 0x0045EDC0
void Renderer::FBFloat32Resource::BlendFrom(FrameBufferResource *other, float duration)
{
    if (other != 0 && other->kind == 3)
    {
        float from = static_cast<FBFloat32Resource *>(other)->GetValue();
        float d = value - from;
        if (fabs(d) > 0.000001f)
            ramp.Begin(&from, &value, duration);
    }
}

// From src/Rendering/0x0045EE20_Renderer_FBVector4fResource_SetAttribute.cpp
// FUNCTION: 0x0045EE20
void Renderer::FBVector4fResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"value") == 0)
    {
        int r = swscanf(value, L"%f %f %f %f", &vecRaw[0], &vecRaw[1], &vecRaw[2], &vecRaw[3]);
        dirty = r == 4;
        return;
    }
    if (_wcsicmp(name, L"expose") == 0)
    {
        if (_wcsicmp(value, L"true") == 0)
        {
            exposed = 1;
            exposeMode = 0;
            return;
        }
        exposed = 0;
        return;
    }
    if (_wcsicmp(name, L"animatable") == 0)
    {
        animatable = _wcsicmp(value, L"true") == 0;
    }
}

// From src/Rendering/0x0045EEE0_Renderer_FBEclipseResource_OnEvent.cpp
// FUNCTION: 0x0045EEE0
void Renderer::FBEclipseResource::OnEvent(int event)
{
    if (held)
    {
        return;
    }
    if (event == 2)
    {
        int e = engineValue;
        if (e == 0)
        {
            DisplaySettings r;
            Graphics::GraphicsDriver *d = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            r = d->GetDisplaySettings();
            value = (float)(unsigned)r.width;
            return;
        }
        if (e == 1)
        {
            DisplaySettings r;
            Graphics::GraphicsDriver *d = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            r = d->GetDisplaySettings();
            value = (float)(unsigned)r.height;
            return;
        }
        if (e == 2)
        {
            value = g_graphics->frameSeconds + value;
            return;
        }
        if (e == 3)
        {
            value = g_sceneFocalPlane;
            return;
        }
        return;
    }
    if (event == 0)
    {
        if (engineValue == 2)
        {
            value = 0.0f;
        }
        int e = engineValue;
        if (e == 0)
        {
            DisplaySettings r;
            Graphics::GraphicsDriver *d = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            r = d->GetDisplaySettings();
            value = (float)(unsigned)r.width;
            return;
        }
        if (e == 1)
        {
            DisplaySettings r;
            Graphics::GraphicsDriver *d = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            r = d->GetDisplaySettings();
            value = (float)(unsigned)r.height;
            return;
        }
        return;
    }
    if (event == 4)
    {
        if (engineValue == 2)
        {
            value = 0.0f;
        }
    }
}

// From src/Rendering/0x0045F080_FloatRamp_Advance.cpp
// FUNCTION: 0x0045F080
void FloatRamp::Advance(float dt)
{
    float zero = 0.0f;
    if (duration > zero && elapsed < duration)
    {
        dt = elapsed + dt;
        elapsed = dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        dt = elapsed / duration;
        t = dt;
        if (dt >= 1.0f)
        {
            t = 1.0f;
            active = 0;
            current = (to - from) * t + from;
            return;
        }
        current = (to - from) * t + from;
    }
}

// From
// src/Rendering/0x0045F180_Renderer_FBFloat32Resource_FBFloat32Resource.cpp
// FUNCTION: 0x0045F180
Renderer::FBFloat32Resource::FBFloat32Resource(const ECBase::ECString &name)
    : FrameBufferResource(name, 3), value(0.0f), rangeMin(0.0f), rangeMax(0.0f)
{
    dirty = false;
}

// From src/Rendering/0x0045F1C0_Renderer_FrameBufferResource_IsValid.cpp
// FUNCTION: 0x0045F1C0
bool Renderer::FrameBufferResource::IsValid()
{
    return dirty;
}

// FUNCTION: 0x0045F1D0
int Renderer::FrameBufferEffect::LoadEffectFile(const ECBase::ECString &name,
                                                ECBase::ECDynArray<FrameBufferEffect *> &effects)
{
    ::Renderer::FBEffectBuilderXML2 *builder = 0;
    int before = effects.size();
    ECBase::ECString path = name + L".ffx.xml";
    Resources res = Resources::Find(path, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        builder = new ::Renderer::FBEffectBuilderXML2(parser, &effects);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
        delete builder;
    }
    int after = effects.size();
    return after - before;
}

// FUNCTION: 0x0045F310
void Renderer::FrameBufferEffect::EnableDependencies()
{
    unsigned int count = requirements.size();
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *effect = requirements[i];
        if (!effect->enabled)
        {
            effect->SetEnabled(true);
            effect->UpdateDependencies(1);
        }
    }
}

// From src/Rendering/0x0045F380_Renderer_FBIAssignFloat32ToResource_Execute.cpp
// FUNCTION: 0x0045F380
void Renderer::FBIAssignFloat32ToResource::Execute()
{
    if (this->enabled != 0)
    {
        float v = this->value;
        this->target->SetValue(v);
    }
}

// From
// src/Rendering/0x0045F3A0_Renderer_FBIAssignFloat32FromResource_FBIAssignFloat32FromResource.cpp
// FUNCTION: 0x0045F3A0
Renderer::FBIAssignFloat32FromResource::FBIAssignFloat32FromResource(void *resource, void *filter, const wchar_t *param)
    : FrameBufferInstruction(1)
{
    if (filter != 0 && resource != 0 && param != 0)
    {
        ECBase::ECString name(param);
        field10 = (FBFloat32Resource *)resource;
        field0C = ((FrameBufferFilter *)filter)->GetFloatParameter(&name);
        if (field0C == 0)
        {
            field0C = ((FrameBufferFilter *)filter)->SetFloatParameter(&name, field10->GetValue());
        }
        if (field0C != 0)
        {
            field4 = 1;
        }
    }
}

// From
// src/Rendering/0x0045F490_Renderer_FBIAssignFloat32FromResource_Execute.cpp
// FUNCTION: 0x0045F490
void Renderer::FBIAssignFloat32FromResource::Execute()
{
    if (field4 != 0)
    {
        *field0C = field10->GetValue();
    }
}

// From src/Rendering/0x0045F4B0_Renderer_FBFloat32Resource_OnEvent.cpp
// FUNCTION: 0x0045F4B0
void Renderer::FBFloat32Resource::OnEvent(int event)
{
    if (event == 2 && ramp.active)
    {
        FloatRamp *r = &ramp;
        r->Advance(g_effectDeltaTime);
    }
}

// FUNCTION: 0x0045F4E0
int Renderer::FrameBufferEffect::GetStageCount() const
{
    FrameBufferStage **first = stages.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(stages.RawLast() - first);
}

// FUNCTION: 0x0045F500
Renderer::FrameBufferStage *Renderer::FrameBufferEffect::GetStage(unsigned int index)
{
    if (index < stages.size())
    {
        return (*stages.GetOrDefault(index));
    }
    return 0;
}

// From src/Rendering/0x0045F550_Renderer_FrameBufferFilter_Refresh.cpp
// FUNCTION: 0x0045F550
void Renderer::FrameBufferFilter::Refresh()
{
    unsigned i = 0;
    while (i < instructions.size())
    {
        instructions[i]->Refresh();
        ++i;
    }
}

// From src/Rendering/0x0045F5B0_Renderer_FBIDumpRenderTarget_Execute.cpp
// FUNCTION: 0x0045F5B0
void Renderer::FBIDumpRenderTarget::Execute()
{
    if (this->enabled != 0)
    {
        ::Renderer::DumpDevice *dev = *(::Renderer::DumpDevice **)((char *)this->target + 0x54);
        ::Renderer::DumpQuad q;
        q.a = 0;
        q.b = 0;
        q.c = 0;
        q.d = 0;
        void *buf = (void *)this->name.c_str();
        dev->Slot5(buf, 2, q, 0);
    }
}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect *effect)
{
    ECBase::ECDynArray<FrameBufferEffect *> *d = &dependents;
    unsigned int index = 0;
    unsigned int count = d->size();
    bool removed = false;
    do
    {
        if ((unsigned int)index >= (unsigned int)count)
        {
            return;
        }
        if ((*d)[index] == effect)
        {
            removed = true;
            d->RemoveAt(index);
        }
        index = index + 1;
    } while (!removed);
}

// FUNCTION: 0x0045F680
void Renderer::FrameBufferEffect::DetachFromRequirements()
{
    unsigned count = requirements.size();

    for (unsigned i = 0; i < count;)
    {
        requirements[i]->RemoveDependent(this);
        if (i + 1 < count)
        {
            ++i;
            continue;
        }
        break;
    }
}

// FUNCTION: 0x0045F6E0
void Renderer::FrameBufferStage::Refresh()
{
    for (unsigned int i = 0; i < filters.size(); ++i)
    {
        FrameBufferFilter *const *p =
            (i < filters.size()) ? filters.RawFirst() + i : &ECBase::ECDynArray<FrameBufferFilter *>::s_default;
        (*p)->Refresh();
    }
}

// FUNCTION: 0x0045F770
void Renderer::FrameBufferEffect::BroadcastEvent(int event)
{
    WStringMap<FrameBufferResource *>::Iterator i;
    for (resources.Begin(i); i.valid; resources.Next(i))
    {
        resources.Value(i)->OnEvent(event);
    }
}

// FUNCTION: 0x0045F820
void Renderer::FrameBufferEffect::Refresh()
{
    for (unsigned int i = 0; i < stages.size(); ++i)
    {
        FrameBufferStage **p =
            (i < stages.size()) ? stages.RawFirst() + i : &ECBase::ECDynArray<FrameBufferStage *>::s_default;
        (*p)->Refresh();
    }
}

// FUNCTION: 0x0045F870
void Renderer::FrameBufferEffect::UpdateDependencies(unsigned int flags)
{
    if (flags & 1)
    {
        EnableDependencies();
    }
    if (flags & 2)
    {
        ReleaseRequirements();
    }
    if (flags & 4)
    {
        DetachFromRequirements();
    }
}

typedef WStringMap<Renderer::FrameBufferResource *> RMap;

// Begin with the empty case first (the branch order here: jne to the begin()
// path).
static __forceinline void BeginE(RMap &m, RMap::Iterator &it)
{
    if (m.map.empty())
        it.valid = false;
    else
    {
        it.it = m.map.begin();
        it.valid = true;
    }
}

// From src/Rendering/0x0045F8A0_Renderer_FrameBufferEffect_BlendFrom.cpp
// FUNCTION: 0x0045F8A0
void Renderer::FrameBufferEffect::BlendFrom(void *otherPtr, float duration)
{
    FrameBufferEffect *other = (FrameBufferEffect *)otherPtr;
    if (other && other->name == name)
    {
        RMap::Iterator i, j;
        RMap &b = other->resources;
        BeginE(resources, i);
        BeginE(b, j);
        while (i.valid)
        {
            resources.Value(i)->BlendFrom(b.Value(j), duration);
            resources.Next(i);
            b.Next(j);
        }
    }
}

// FUNCTION: 0x0045FA10
void Renderer::FrameBufferEffect::SetEnabled(bool enabled)
{
    unsigned char old = this->enabled;
    this->enabled = enabled;
    if (!enabled)
    {
        if (old)
        {
            Run(1);
            UpdateDependencies(2);
        }
    }
    else
    {
        if (!old)
        {
            Run(0);
            UpdateDependencies(1);
        }
    }
}

// FUNCTION: 0x0045FA60
Renderer::FrameBufferStage *Renderer::FrameBufferEffect::FindStage(const ECBase::ECString &name)
{
    unsigned count = stages.size();
    FrameBufferStage **base = stages.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString *stageName = &base[i]->name;
        if (*stageName == name)
            return base[i];
    }
    return 0;
}

// FUNCTION: 0x0045FAE0
void Renderer::FrameBufferEffect::ReleaseRequirements()
{
    unsigned count = requirements.size();
    for (unsigned i = 0; i < count; ++i)
    {
        FrameBufferEffect *req = (*requirements.GetOrDefault(i));
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do
        {
            if (j < dcount)
            {
                FrameBufferEffect *d = (*req->dependents.GetOrDefault(j));
                if (d != this)
                    any |= d->enabled;
                ++j;
            }
            else
            {
                break;
            }
        } while (!any);
        if (!any)
        {
            req->SetEnabled(false);
            req->UpdateDependencies(2);
        }
    }
}

// From src/Rendering/0x0045FBD0_Renderer_FrameBufferFilter_Execute.cpp
// FUNCTION: 0x0045FBD0
void Renderer::FrameBufferFilter::Execute()
{
    FrameBufferInstruction *const *start = instructions.GetData();
    unsigned count = instructions.size();
    for (unsigned i = 0; i < count; ++i)
        start[i]->Execute();
}

// From
// src/Rendering/0x0045FC40_Renderer_FBRenderTargetResource_FBRenderTargetResource.cpp
// FUNCTION: 0x0045FC40
Renderer::FBRenderTargetResource::~FBRenderTargetResource()
{
    bool d = dirty;
    if (d && (configurationFlags & 0x80) != 0)
    {
        FrameBufferEffects::RemoveAutoClearTarget(this);
    }
    ReleaseTexture();
}

// From src/Rendering/0x0045FCD0_Renderer_FrameBufferStage_Run.cpp
// FUNCTION: 0x0045FCD0
void Renderer::FrameBufferStage::Run(int ev)
{
    if (ev == event)
    {
        FrameBufferFilter **begin = filters.RawFirst();
        FrameBufferFilter **base;
        int n = begin == 0 ? 0 : filters.RawLast() - begin;
        if (n != 0)
        {
            if (begin > filters.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            if (begin >= filters.RawLast())
            {
                _invalid_parameter_noinfo();
            }
            base = begin;
        }
        else
        {
            base = 0;
        }
        int count = filters.RawFirst() == 0 ? 0 : filters.RawLast() - filters.RawFirst();
        for (unsigned i = 0; i < (unsigned)count; ++i)
        {
            base[i]->Execute();
        }
    }
}

// From src/Rendering/0x0045FD40_Renderer_FrameBufferStage_RunOwnEvent.cpp
// FUNCTION: 0x0045FD40
void Renderer::FrameBufferStage::RunOwnEvent()
{
    Run(event);
}

// FUNCTION: 0x0045FD50
template <> void WStringMap<Renderer::FrameBufferResource *>::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}

// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event)
{
    if (enabled != 0 && minLod <= (int)g_graphicsDetailLevel)
    {
        BroadcastEvent(event);
        ECBase::ECDynArray<FrameBufferStage *> *v = &stages;
        FrameBufferStage **items = v->DataOrNull();
        FrameBufferStage **first = v->RawFirst();
        int count;
        if (first == 0)
        {
            count = 0;
        }
        else
        {
            count = ((int)v->RawLast() - (int)first) >> 2;
        }
        for (int i = 0; i < count; ++i)
        {
            items[i]->Run(event);
        }
    }
}

// FUNCTION: 0x00460280
void Renderer::FrameBufferEffect::AddResource(FrameBufferResource *resource)
{
    const ECBase::ECString &key = resource->name;
    ResourceMap::iterator end = resources.map.end();
    if (resources.map.find(key) == end)
    {
        resources.Insert(key, resource);
    }
}

// FUNCTION: 0x004602D0
Renderer::FrameBufferResource *Renderer::FrameBufferEffect::FindResource(const ECBase::ECString *name)
{
    ResourceMap::iterator end = resources.map.end();
    if (resources.map.find(*name) != end)
    {
        return resources.map[*name];
    }
    return 0;
}

// FUNCTION: 0x00460370
void Renderer::FrameBufferEffect::AddStage(FrameBufferStage *stage)
{
    if (stage != 0)
    {
        stages.push_back(stage);
    }
}

// From src/Rendering/0x00460390_Renderer_FrameBufferStage_FrameBufferStage.cpp
// FUNCTION: 0x00460390
Renderer::FrameBufferStage::~FrameBufferStage()
{
    filters.DeleteAll(true);
}

// From src/Rendering/0x00460400_Renderer_FrameBufferStage_AddFilter.cpp
// FUNCTION: 0x00460400
void Renderer::FrameBufferStage::AddFilter(FrameBufferFilter *filter)
{
    if (filter != 0 && filter->enabled)
    {
        filters.push_back(filter);
        filtersDirty = true;
    }
}

// From
// src/Rendering/0x00460430_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x00460430
Renderer::FrameBufferFilter::FrameBufferFilter(ECBase::ECString *name, ECBase::ECString *materialName) : instructions(0)
{
    this->name = *name;
    ownsMaterial = false;
    enabled = false;
    this->material = 0;
    if (materialName->operator!=(&g_emptyString))
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectInstance *inst =
            static_cast<Graphics::MaterialObjectInstance *>(mgr->CreateInstance(materialName));
        this->material = inst;
        if (inst != 0)
        {
            ownsMaterial = true;
            enabled = true;
        }
    }
    else
    {
        enabled = true;
    }
}

// From
// src/Rendering/0x004604E0_Renderer_FrameBufferFilter_FrameBufferFilter.cpp
// FUNCTION: 0x004604E0
Renderer::FrameBufferFilter::~FrameBufferFilter()
{
    instructions.DeleteAll(true);
    if (ownsMaterial)
    {
        delete material;
        material = 0;
    }
}

// From src/Rendering/0x00460570_Renderer_FrameBufferFilter_AddInstruction.cpp
// FUNCTION: 0x00460570
void Renderer::FrameBufferFilter::AddInstruction(FrameBufferInstruction *instruction)
{
    if (instruction->enabled)
        instructions.push_back(instruction);
}

// the exe sets no cleanup state around this new: its constructor (0x0045D3C0)
// cannot throw (open: was its body visible here, in the original unit?)

namespace Renderer
{
bool __cdecl BindTargetToFilter(void *, void *, wchar_t *);

#pragma strict_gs_check(on)

// From src/Rendering/0x00460590_Renderer_FBParseAssignment.cpp
// FUNCTION: 0x00460590
bool __cdecl FBParseAssignment(wchar_t *lhs, FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    ECBase::ECString name(lhs);
    FBFloat32Resource *resource = (FBFloat32Resource *)(effect->FindResource(&name));
    wchar_t *token = wcstok(0, L" \t");
    while (!_wcsicmp(token, L"="))
    {
        token = wcstok(0, L" \t");
        if (!token)
            return false;
    }
    if (resource)
    {
        if (!iswdigit(*token))
            return false;
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32ToResource(
            (FBFloat32Resource *)resource, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    name.Assign(token);
    resource = (FBFloat32Resource *)(effect->FindResource(&name));
    if (resource)
    {
        FrameBufferInstruction *ins = 0;
        switch (resource->kind)
        {
        case 3:
            ins = (FrameBufferInstruction *)new FBIAssignFloat32FromResource(resource, filter, lhs);
            break;
        case 4:
            ins = (FrameBufferInstruction *)new FBIAssignVector4fFromResource(resource, filter, lhs);
            break;
        case 5:
            ins = (FrameBufferInstruction *)new FBIAssignEclipseParameter((EclipseSource *)resource, filter, lhs);
            break;
        case 0:
            return BindTargetToFilter(filter, resource, lhs);
        case 1: {
            int index = static_cast<FBBackbufferResource *>(static_cast<FrameBufferResource *>(resource))->sizeClass;
            return BindTargetToFilter(filter, GetPreallocatedResource(index), lhs);
        }
        default:
            return false;
        }
        if (ins)
        {
            if (ins->enabled)
            {
                filter->AddInstruction(ins);
                return true;
            }
            delete ins;
        }
        return false;
    }
    if (iswdigit(*token))
    {
        FrameBufferInstruction *ins = (FrameBufferInstruction *)new FBIAssignFloat32(filter, lhs, (float)_wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    unsigned pos = name.find(L'.', 0);
    if (!pos)
        return false;
    ECBase::ECString base = name.CheckedSubstring(0u, pos);
    ECBase::ECString field = name.CheckedSubstring(pos + 1, name.size() - pos - 1);
    resource = (FBFloat32Resource *)(effect->FindResource(&base));
    if (!resource || (resource->kind != 0 && resource->kind != 1))
        return false;
    FBFloat32Resource *target = 0;
    switch (resource->kind)
    {
    case 0:
        target = resource;
        break;
    case 1: {
        int index = static_cast<FBBackbufferResource *>(static_cast<FrameBufferResource *>(resource))->sizeClass;
        target = (FBFloat32Resource *)GetPreallocatedResource(index);
        break;
    }
    }
    FrameBufferInstruction *ins;
    if (!_wcsicmp(field.c_str(), L"width"))
        ins = new FBIAssignFloat32(filter, lhs,
                                   static_cast<float>(static_cast<unsigned int>(
                                       reinterpret_cast<IFBGenericSurfaceResource *>(target)->width)));
    else if (!_wcsicmp(field.c_str(), L"height"))
        ins = new FBIAssignFloat32(filter, lhs,
                                   static_cast<float>(static_cast<unsigned int>(
                                       reinterpret_cast<IFBGenericSurfaceResource *>(target)->height)));
    else
        return false;
    if (ins && ins->enabled)
    {
        filter->AddInstruction(ins);
        return true;
    }
    return false;
}

} // namespace Renderer

// From src/Rendering/0x00460A40_Renderer_FBParseCopy.cpp
// FUNCTION: 0x00460A40
bool __cdecl Renderer::FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    FrameBufferFilter *f = (FrameBufferFilter *)filter;
    FrameBufferEffect *e = (FrameBufferEffect *)effect;
    ECBase::ECString source(wcstok(0, L" \t"));
    int mode = 5;
    wchar_t *token = wcstok(0, L" \t");
    while (_wcsicmp(token, L"to") == 0)
    {
        token = wcstok(0, L" \t");
        if (!token)
            return false;
    }
    ECBase::ECString dest(token);
    int state = 0;
    token = wcstok(0, L" \t");
    while (token && state != 2)
    {
        switch (state)
        {
        case 0:
            state = _wcsicmp(token, L"filter") ? 2 : 1;
            break;
        case 1:
            if (!_wcsicmp(token, L"point"))
                mode = 6;
            else if (!_wcsicmp(token, L"linear"))
                mode = 7;
            state = 2;
            break;
        }
        token = wcstok(0, L" \t");
    }
    register FrameBufferInstruction *instruction;
    if (source.EqualsNoCase(L"backbuffer"))
    {
        FrameBufferResource *dst = e->FindResource(&dest);
        if (!dst)
            return false;
        if (dst->kind != 0 && dst->kind != 1)
            return false;
        ResolveTarget(dst);
        static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->GetDisplaySettings();
        FBICopyBackbufferToTarget *created = new FBICopyBackbufferToTarget(dst);
        instruction = reinterpret_cast<FrameBufferInstruction *>(created);
    }
    else
    {
        FrameBufferResource *src = e->FindResource(&source);
        if (!src)
            return false;
        FrameBufferResource *dst = e->FindResource(&dest);
        if (!dst)
            return false;
        int srcKind = src->kind;
        int dstKind = dst->kind;
        if (srcKind != 0 || dstKind != 0)
            return false;
        FBICopyTargetToTarget *created =
            new FBICopyTargetToTarget((RenderTargetObj *)src, (RenderTargetObj *)dst, mode);
        instruction = reinterpret_cast<FrameBufferInstruction *>(created);
    }
    _ReadWriteBarrier();
    if (instruction)
    {
        if (instruction->enabled)
        {
            f->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

#pragma strict_gs_check(off)

// Isolate legacy dependency declarations supplied by the consolidated headers.

template <> __declspec(noalias) int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

}

void *g_pendingFBBind;

namespace Renderer
{
// FUNCTION: 0x00460CE0
bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    enum ParseState
    {
        ReadTarget,
        AfterTarget,
        ReadSlot,
        AfterSlot,
        CheckViewport = 5,
        AfterViewportKeyword,
        ReadViewportMode,
        Finished
    };
    enum SpecialTarget
    {
        NoSpecialTarget,
        BackBuffer,
        NullTarget
    };
    enum ViewportMode
    {
        Original,
        Recalculate,
        Stored
    };

    FrameBufferResource *resource = 0;
    wchar_t *token = wcstok(0, L" \t");
    int slot = 0;
    ParseState state = ReadTarget;
    SpecialTarget special = NoSpecialTarget;
    ViewportMode viewport = Original;
    while (token && state != Finished)
    {
        switch (state)
        {
        case ReadTarget: {
            ECBase::ECString name(token);
            resource = effect->FindResource(&name);
            if (resource && resource->kind != 0 && resource->kind != 1)
                return false;
            if (resource && resource->kind == 1)
            {
                slot = static_cast<FBBackbufferResource *>(resource)->sizeClass;
                state = AfterSlot;
            }
            else
            {
                if (!resource)
                {
                    if (_wcsicmp(token, L"at") == 0)
                        state = ReadSlot;
                    else if (_wcsicmp(token, L"viewport") == 0)
                        state = AfterViewportKeyword;
                    else if (_wcsicmp(token, L"backbuffer") == 0)
                        special = BackBuffer;
                    else if (_wcsicmp(token, L"null") == 0)
                        special = NullTarget;
                    break;
                }
                state = AfterTarget;
            }
            break;
        }
        case AfterTarget:
            if (_wcsicmp(token, L"at") == 0)
                state = ReadSlot;
            else if (_wcsicmp(token, L"viewport") == 0)
                state = AfterViewportKeyword;
            break;
        case ReadSlot:
            iswdigit(*token);
            slot = _wtoi(token);
            state = AfterSlot;
            break;
        case AfterSlot:
            if (_wcsicmp(token, L"viewport") == 0)
            {
                state = ReadViewportMode;
                break;
            }
            // A nonmatching token falls through to the second viewport check.
        case CheckViewport:
        case AfterViewportKeyword:
            if (_wcsicmp(token, L"viewport") == 0)
                state = ReadViewportMode;
            break;
        case ReadViewportMode:
            if (_wcsicmp(token, L"original") == 0)
                viewport = Original;
            else if (_wcsicmp(token, L"recalculate") == 0)
                viewport = Recalculate;
            else if (_wcsicmp(token, L"stored") == 0)
                viewport = Stored;
            state = Finished;
            break;
        }
        token = wcstok(0, L" \t");
    }

    FrameBufferInstruction *instruction = 0;
    if (resource)
    {
        if (resource->kind == 1)
        {
            RenderTarget *target = static_cast<RenderTarget *>(GetPreallocatedResource(slot));
            instruction = new FBIBindTarget(target, slot, viewport);
            g_pendingFBBind = target;
        }
        else
        {
            instruction = new FBIBindTarget(reinterpret_cast<RenderTarget *>(resource), slot, viewport);
            g_pendingFBBind = resource;
        }
    }
    else
    {
        switch (special)
        {
        case BackBuffer:
            instruction = new FBIBindBackBuffer(viewport);
            g_pendingFBBind = 0;
            break;
        case NullTarget:
            instruction = new FBIBindTarget(0, slot, Original);
            g_pendingFBBind = 0;
            break;
        }
    }
    if (instruction)
    {
        if (instruction->enabled)
        {
            filter->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

} // namespace Renderer

// FUNCTION: 0x004610A0
bool Renderer::FrameBufferEffect::ParseRunInstruction(FrameBufferFilter *filter, FrameBufferEffect *) throw()
{
    FBIRunSemantic *instruction;
    wchar_t *token = wcstok(0, L" \t");
    if (token == 0 || _wcsicmp(token, L"preferred") == 0)
    {
        void *target = filter->FindSemantic(0);
        if (target == 0)
        {
            return false;
        }
        instruction = new FBIRunSemantic(filter, target, g_pendingFBBind);
    }
    else
    {
        if (_wcsicmp(token, L"semantic") != 0)
        {
            return false;
        }
        wchar_t *name = wcstok(0, L" \t");
        if (name == 0)
        {
            return false;
        }
        void *target = filter->FindSemantic(name);
        if (target == 0)
        {
            return false;
        }
        instruction = new FBIRunSemantic(filter, target, g_pendingFBBind);
    }
    g_pendingFBBind = 0;
    if (instruction != 0)
    {
        if (instruction->enabled != 0)
        {
            filter->AddInstruction(instruction);
            return true;
        }
        delete instruction;
    }
    return false;
}

namespace Renderer
{
bool __cdecl FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect);

}

// FUNCTION: 0x00461190
bool __cdecl Renderer::FBParseDump(FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    wchar_t *tok = wcstok(0, L" \t");
    if (tok == 0)
    {
        return false;
    }
    ECBase::ECString name(tok);
    FrameBufferResource *target = effect->FindResource(&name);
    tok = wcstok(0, L" \t");
    ECBase::ECString path;
    if (tok == 0)
    {
        path = target->name + ".dds";
    }
    else
    {
        path.Assign(tok);
    }
    if (target->kind == 0)
    {
        FBIDumpRenderTarget *inst = new FBIDumpRenderTarget(target, &path);
        if (inst != 0)
        {
            if (inst->enabled != 0)
            {
                filter->AddInstruction(inst);
                return true;
            }
            delete inst;
        }
    }
    return false;
}

// FUNCTION: 0x00461400
Renderer::FrameBufferEffect::FrameBufferEffect(const wchar_t *name)
    : enabled(0), stages(0), resources(0), dependents(0), requirements(0)
{
    layer = 0;
    minLod = 0;
    availability88 = 0;
    this->name.Assign(name);
}

// FUNCTION: 0x004614B0
Renderer::FrameBufferEffect::~FrameBufferEffect()
{
    UpdateDependencies(6);
    stages.DeleteAll(true);
    resources.ClearAndDeleteValues();
}

namespace Renderer
{
bool __cdecl FBParseAssignment(wchar_t *name, FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseCopy(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseBind(FrameBufferFilter *filter, FrameBufferEffect *effect);

bool __cdecl FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line);

} // namespace Renderer

// FUNCTION: 0x00461570
bool __cdecl Renderer::FBParseFilterLine(FrameBufferEffect *effect, FrameBufferFilter *filter, wchar_t *line)
{
    static const wchar_t *s_filterLineSeparators = L" \t";
    wchar_t *token = wcstok(line, s_filterLineSeparators);
    if (token != 0)
    {
        if (_wcsicmp(token, L"copy") == 0)
        {
            return FBParseCopy(filter, effect);
        }
        if (_wcsicmp(token, L"bind") == 0)
        {
            return FBParseBind(filter, effect);
        }
        if (_wcsicmp(token, L"run") == 0)
        {
            return FrameBufferEffect::ParseRunInstruction(filter, effect);
        }
        if (_wcsicmp(token, L"dump") == 0)
        {
            return FBParseDump(filter, effect);
        }
        return FBParseAssignment(token, filter, effect);
    }
    return false;
}

// From
// src/Rendering/0x00461640_Renderer_FBRenderTargetResource_SetAttribute.cpp
// FUNCTION: 0x00461640
void Renderer::FBRenderTargetResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    ((::Renderer::IFBGenericSurfaceResource *)this)->::Renderer::IFBGenericSurfaceResource::SetAttribute(name, value);
    if (_wcsicmp(name, L"format") == 0)
    {
        configurationFlags |= 1;
    }
    else if (_wcsicmp(name, L"depth") == 0)
    {
        int fmt = 0x1c;
        if (_wcsicmp(value, L"d24x8") == 0)
        {
            fmt = 0x1d;
        }
        depthFormat = fmt;
        if (_wcsicmp(value, L"backbuffer") == 0)
        {
            configurationFlags |= 4;
        }
        else
        {
            configurationFlags |= 2;
        }
    }
    else if (_wcsicmp(name, L"width") == 0)
    {
        if (_wcsicmp(value, L"backbuffer_width") == 0)
        {
            configurationFlags |= 0x20;
        }
    }
    else if (_wcsicmp(name, L"height") == 0)
    {
        if (_wcsicmp(value, L"backbuffer_height") == 0)
        {
            configurationFlags |= 0x40;
        }
    }
    else
    {
        if (_wcsicmp(name, L"shared") == 0)
        {
            if (_wcsicmp(value, L"true") == 0)
            {
                configurationFlags |= 0x10;
                return;
            }
        }
        if (_wcsicmp(name, L"properties") == 0)
        {
            ApplyProperties(value);
        }
        else if (_wcsicmp(name, L"autoclear") == 0)
        {
            configurationFlags |= 0x80;
            WideStringStream ss;
            ss.WideIostreamClearAndWrite(value);
            float *p = (float *)&autoClearColor;
            if (!ss.AtEnd())
            {
                do
                {
                    if (p > &autoClearColor.color.a)
                        break;
                    ss.stream >> *p;
                    p = p + 1;
                } while (!ss.AtEnd());
            }
        }
    }
}

// From
// src/Rendering/0x00461860_Renderer_FBTextureResource_FBTextureResource.cpp
// FUNCTION: 0x00461860
Renderer::FBTextureResource::FBTextureResource(const ECBase::ECString &name) : FrameBufferResource(name, 2), sp(0)
{
    text = name;
}

namespace Renderer
{
// FUNCTION: 0x004618F0
FBTextureResource::~FBTextureResource()
{
}
} // namespace Renderer
