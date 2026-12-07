// Original translation unit of FrameBufferEffect.obj (0x0045D070..0x00461EA0).

#include "PCH/GraphicsPCH.h"
#include "WideStringStream.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBIAssignFloat32ToResource.h"
#include "Renderer/FBIAssignFloat32.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FBIAssignEclipseParameter.h"
#include "Renderer/FBIAssignVector4fFromResource.h"
#include "Renderer/FBICopyTargetToTarget.h"
#include "Renderer/FBICopyBackbufferToTarget.h"
#include "Renderer/FBIBindTarget.h"
#include "Graphics/RenderTarget.h"
#include "D3DDriver/D3DViewport.h"
#include "Renderer/FBIBindBackBuffer.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FBEffectBuilderXML2.h"
#include "Renderer/SubmissionQueueProgram.h"
#include "Renderer/Renderer.h"

#undef FindResource

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);
extern "C" double __cdecl _wtof(const wchar_t *s);
int __cdecl swscanf(const wchar_t *buffer, const wchar_t *format, ...);
wchar_t *__cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);
wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);
int __cdecl _wtoi(const wchar_t *string);

inline void *operator new(unsigned, int *p)
{
    return p;
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern float g_sceneFocalPlane;
extern int g_graphicsDetailLevel;
extern ECBase::ECString g_emptyString;
extern Graphics::RenderTarget *g_mainRenderTarget;
extern void _invalid_parameter_noinfo();
static wchar_t s_buffer[128];
static unsigned s_anonymousCount;
void *g_pendingFBBind;

void RemoveAutoClearTarget(void *target);

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;
typedef ResourceMap::_Mybase ResourceTree;

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferStage *>::~ECDynArray()
{
}

template <> inline __declspec(noinline) ECBase::ECDynArray<Renderer::FrameBufferEffect *>::~ECDynArray()
{
}

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();
// Externally defined specializations (owned by GUIMap.cpp / ScreenFade.cpp).
template <> Graphics::Texture *Multithreading::SynchSafePointer<Graphics::Texture>::Get();
template <> void ECBase::ECDynArray<Renderer::FrameBufferEffect *>::RemoveAt(unsigned int);
template <> ECBase::ECDynArray<Renderer::FrameBufferEffect *>::ECDynArray(unsigned int);

template <>
inline Renderer::FrameBufferStage *&ECBase::ECDynArray<Renderer::FrameBufferStage *>::operator[](unsigned int n)
{
    if (n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst)))
    {
        if (!(n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst))))
            _invalid_parameter_noinfo();
        return this->_Myfirst[n];
    }
    return s_default;
}

template <>
inline Renderer::FrameBufferInstruction *&ECBase::ECDynArray<Renderer::FrameBufferInstruction *>::operator[](
    unsigned int n)
{
    if (n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst)))
    {
        if (!(n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst))))
            _invalid_parameter_noinfo();
        return this->_Myfirst[n];
    }
    return s_default;
}

template <>
inline Renderer::FrameBufferFilter *&ECBase::ECDynArray<Renderer::FrameBufferFilter *>::operator[](unsigned int n)
{
    if (n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst)))
    {
        if (!(n < (this->_Myfirst == 0 ? 0u : (unsigned int)(this->_Mylast - this->_Myfirst))))
            _invalid_parameter_noinfo();
        return this->_Myfirst[n];
    }
    return s_default;
}

namespace Renderer
{
extern float g_effectDeltaTime;
extern WStringMap<Multithreading::SynchSafePointer<int> > s_sharedTargets;

void *__cdecl GetPreallocatedResource(int index);
void *__cdecl GetSharedTarget(void *name);
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<int> *handle);
void AddClearedResource(void *effect);
void SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot);
void __cdecl BindMainRenderTarget(unsigned char flag);
bool __cdecl FBParseCopy(FrameBufferFilter *, FrameBufferEffect *);
FrameBufferResource *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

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

class FBITargetSub
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

class FBITarget
{
  public:
    int pad0[0x15];
    FBITargetSub *sub;
};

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
} // namespace Renderer

// The original passes the left operand in ECX and the return buffer on the stack.
// A VC8 single-inheritance member pointer expresses that convention.
template <class T> struct LinkedStringOperation
{
    typedef std::wstring(__cdecl *Function)(const std::wstring &, T);
    typedef std::wstring (std::wstring::*Member)(T) const;

    static Member Bind(Function operation)
    {
        union {
            Function function;
            Member member;
        } entry;
        entry.function = operation;
        return entry.member;
    }
};

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

static __forceinline Renderer::FrameBufferEffect *&AtOrDefault(ECBase::ECDynArray<Renderer::FrameBufferEffect *> &a,
                                                               unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return ECBase::ECDynArray<Renderer::FrameBufferEffect *>::s_default;
}

// FUNCTION: 0x0045D070 Renderer::FrameBufferInstruction::~FrameBufferInstruction
Renderer::FrameBufferInstruction::FrameBufferInstruction() : enabled(0), unk8(0)
{
}

// From
// src/Rendering/0x0045D080_Renderer_FBEclipseResource_FBEclipseResource.cpp
// FUNCTION: 0x0045D080
Renderer::FBEclipseResource::FBEclipseResource(const ECBase::ECString &name) : ::Renderer::FrameBufferResource(name, 5)
{
    this->value = 0.0f;
    this->held = false;
    this->dirty = false;
    this->engineValue = 4;
}

// From
// src/Rendering/0x0045D0E0_Renderer_FBBackbufferResource_FBBackbufferResource.cpp
// FUNCTION: 0x0045D0E0
Renderer::FBBackbufferResource::FBBackbufferResource(const ECBase::ECString &name, int sizeClass)
    : FrameBufferResource(name, 1)
{
    this->sizeClass = sizeClass;
}

// From
// src/Rendering/0x0045D110_Renderer_FrameBufferFilter_GetFloatParameter.cpp
// FUNCTION: 0x0045D110
float *Renderer::FrameBufferFilter::GetFloatParameter(void *name)
{
    if (enabled)
        return material->GetFloatParameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D130_Renderer_FrameBufferFilter_GetVector4Parameter.cpp
// FUNCTION: 0x0045D130
float *Renderer::FrameBufferFilter::GetVector4Parameter(void *name)
{
    if (enabled)
        return material->GetVector4Parameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D150_Renderer_FrameBufferFilter_GetTextureParameter.cpp
// FUNCTION: 0x0045D150
void *Renderer::FrameBufferFilter::GetTextureParameter(void *name)
{
    if (enabled)
    {
        return material->GetTextureParameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D170_Renderer_FrameBufferFilter_SetFloatParameter.cpp
// FUNCTION: 0x0045D170
float *Renderer::FrameBufferFilter::SetFloatParameter(void *name, float initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetFloatParameter(name, &initial, false);
        return material->GetFloatParameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1B0_Renderer_FrameBufferFilter_SetVector4Parameter.cpp
// FUNCTION: 0x0045D1B0
float *Renderer::FrameBufferFilter::SetVector4Parameter(void *name, float *initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetParameter(name, initial, 0);
        return material->GetVector4Parameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1F0_Renderer_FrameBufferFilter_SetTextureParameter.cpp
// FUNCTION: 0x0045D1F0
void *Renderer::FrameBufferFilter::SetTextureParameter(void *name, void *texture_handle)
{
    if (enabled && ownsMaterial)
    {
        material->SetTextureParameterFromHandle(name, texture_handle);
        return material->GetTextureParameter(name);
    }
    return 0;
}

// From src/Rendering/0x0045D230_Renderer_FrameBufferFilter_FindSemantic.cpp
// FUNCTION: 0x0045D230
void *Renderer::FrameBufferFilter::FindSemantic(wchar_t *name)
{
    bool e4 = enabled;
    if (e4 && ownsMaterial)
    {
        if (name != 0)
        {
            return material->FindSemantic(name);
        }
        return material->GetSemantic();
    }
    return 0;
}

namespace Renderer
{
// FUNCTION: 0x0045D2F0
bool __cdecl BindTargetToFilter(void *filter, void *target, wchar_t *param)
{
    FBRenderTargetResource *resource = static_cast<FBRenderTargetResource *>(target);
    if (filter && resource && resource->dirty && param && resource->kind == 0)
    {
        ECBase::ECString s(param);
        FrameBufferFilter *f = (FrameBufferFilter *)filter;
        if (f->GetTextureParameter(&s) != 0)
        {
        }
        else
        {
            f->SetTextureParameter(&s, &resource->textureHandle);
            return true;
        }
    }
    return false;
}
} // namespace Renderer

// From
// src/Rendering/0x0045D3C0_Renderer_FBIAssignFloat32ToResource_FBIAssignFloat32ToResource.cpp
// FUNCTION: 0x0045D3C0
Renderer::FBIAssignFloat32ToResource::FBIAssignFloat32ToResource(FBFloat32Resource *resource, float value)
    : FrameBufferInstruction(3)
{
    if (resource->kind != 3)
    {
        this->enabled = 0;
        return;
    }
    this->target = resource;
    this->value = value;
    this->enabled = 1;
}

// From src/Rendering/0x0045D400_Renderer_FBIAssignFloat32_FBIAssignFloat32.cpp
// FUNCTION: 0x0045D400
Renderer::FBIAssignFloat32::FBIAssignFloat32(::Renderer::FrameBufferFilter *filter, const wchar_t *param, float v)
    : FrameBufferInstruction(0)
{
    if (filter != 0)
    {
        ECBase::ECString name(param);
        value = v;
        target = filter->GetFloatParameter(&name);
        if (target == 0)
        {
            target = filter->SetFloatParameter(&name, value);
        }
        if (target != 0)
        {
            enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D4D0_Renderer_FBIAssignFloat32_Execute.cpp
// FUNCTION: 0x0045D4D0
void Renderer::FBIAssignFloat32::Execute()
{
    if (this->enabled != 0)
    {
        *this->target = this->value;
    }
}

// From
// src/Rendering/0x0045D4E0_Renderer_FBIAssignEclipseParameter_FBIAssignEclipseParameter.cpp
// FUNCTION: 0x0045D4E0
Renderer::FBIAssignEclipseParameter::FBIAssignEclipseParameter(EclipseSource *resource, FrameBufferFilter *filter,
                                                               wchar_t *param)
    : FrameBufferInstruction(2)
{
    if (filter != 0 && resource != 0 && param != 0 && resource->ready != 0)
    {
        ECBase::ECString name(param);
        this->source = resource;
        this->target = filter->GetFloatParameter(&name);
        if (this->target == 0)
        {
            this->target = filter->SetFloatParameter(&name, 0.0f);
        }
        if (this->target != 0)
        {
            this->enabled = 1;
        }
    }
}

// From src/Rendering/0x0045D5D0_Renderer_FBIAssignEclipseParameter_Execute.cpp
// FUNCTION: 0x0045D5D0
void Renderer::FBIAssignEclipseParameter::Execute()
{
    if (this->enabled != 0)
    {
        *this->target = this->source->value;
    }
}

// From
// src/Rendering/0x0045D5F0_Renderer_FBIAssignVector4fFromResource_FBIAssignVector4fFromResource.cpp
// FUNCTION: 0x0045D5F0
Renderer::FBIAssignVector4fFromResource::FBIAssignVector4fFromResource(void *resource, void *filter, wchar_t *param)
    : FrameBufferInstruction(4)
{
    if (filter != 0 && resource != 0 && param != 0)
    {
        ECBase::ECString name(param);
        this->srcBase = (char *)resource;
        ::Renderer::FrameBufferFilter *f = (::Renderer::FrameBufferFilter *)filter;
        this->dest = (Math::VectorUA4f *)f->GetVector4Parameter(&name);
        if (this->dest == 0)
        {
            float *init = (float *)(this->srcBase + 0x2c);
            this->dest = (Math::VectorUA4f *)f->SetVector4Parameter(&name, init);
        }
        if (this->dest != 0)
        {
            this->enabled = 1;
        }
    }
}

// From
// src/Rendering/0x0045D6D0_Renderer_FBIAssignVector4fFromResource_Execute.cpp
// FUNCTION: 0x0045D6D0
void Renderer::FBIAssignVector4fFromResource::Execute()
{
    if (this->enabled != 0)
    {
        this->dest->VectorUA4f::VectorUA4f(this->srcBase + 0x2c);
    }
}

// From
// src/Rendering/0x0045D6F0_Renderer_FBICopyTargetToTarget_FBICopyTargetToTarget.cpp
// FUNCTION: 0x0045D6F0
Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget(FBRenderTargetResource *s, FBRenderTargetResource *d, int f)
    : FrameBufferInstruction(7)
{
    if (s != 0 && d != 0 && s->dirty && d->dirty)
    {
        this->dst = d;
        this->src = s;
        this->param = f;
        this->enabled = true;
    }
}

// From src/Rendering/0x0045D740_Renderer_FBICopyTargetToTarget_Execute.cpp
// FUNCTION: 0x0045D740
void Renderer::FBICopyTargetToTarget::Execute()
{
    if (this->enabled)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->StretchRect(this->src->renderTarget, this->dst->renderTarget, 0, 0, this->param);
    }
}

// From
// src/Rendering/0x0045D780_Renderer_FBICopyBackbufferToTarget_FBICopyBackbufferToTarget.cpp
// FUNCTION: 0x0045D780
Renderer::FBICopyBackbufferToTarget::FBICopyBackbufferToTarget(FBRenderTargetResource *target) : FrameBufferInstruction(8)
{
    if (target != 0)
    {
        this->target = target;
        enabled = 1;
    }
}

// From src/Rendering/0x0045D7B0_Renderer_FBICopyBackbufferToTarget_Execute.cpp
// FUNCTION: 0x0045D7B0
void Renderer::FBICopyBackbufferToTarget::Execute()
{
    if (this->enabled != 0)
    {
        Graphics::GraphicsDriver *drv = Graphics::GetCurrentDriver();
        drv->CopyBackBufferToSurface(this->target->renderTarget, 0);
    }
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Renderer::FBICopyTargetToTarget::Refresh()
{
}

// From src/Rendering/0x0045D7E0_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045D7E0
::Renderer::FBIBindTarget::~FBIBindTarget()
{
    if (viewport != 0)
    {
        Graphics::GetSubmitDriver()->DestroyViewport(viewport);
        viewport = 0;
    }
}

// From src/Rendering/0x0045E410_Renderer_FBIBindTarget_Execute.cpp
#define Slot1 GetW
#define Slot2 GetH
#undef Slot1
#undef Slot2

// From src/Rendering/0x0045D850_Renderer_FBIRunSemantic_FBIRunSemantic.cpp
// FUNCTION: 0x0045D850
::Renderer::FBIRunSemantic::FBIRunSemantic(void *filter, void *semantic, void *target) : FrameBufferInstruction(11)
{
    if (semantic != 0 && filter != 0)
    {
        this->filter = filter;
        this->semantic = semantic;
        this->target = target;
        this->enabled = 1;
    }
}

// From src/Rendering/0x0045D890_Renderer_FBIRunSemantic_Execute.cpp
// FUNCTION: 0x0045D890
void ::Renderer::FBIRunSemantic::Execute()
{
    if (this->enabled != 0)
    {
        ::Renderer::FrameBufferEffects::DrawFilterQuad(this->filter, this->semantic);
        ::Renderer::FBITarget *t = (::Renderer::FBITarget *)this->target;
        if (t != 0)
        {
            t->sub->Slot6();
        }
    }
}

// From
// src/Rendering/0x0045D8C0_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D8C0
Renderer::FBIDumpRenderTarget::FBIDumpRenderTarget(void *target, void *path) : FrameBufferInstruction(13)
{
    if (target != 0)
    {
        this->target = (int)target;
        this->name = *(ECBase::ECString *)path;
        this->enabled = 1;
    }
}

// From
// src/Rendering/0x0045D950_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D950
Renderer::FBIDumpRenderTarget::~FBIDumpRenderTarget()
{
}

// From
// src/Rendering/0x0045D9D0_Renderer_IFBGenericSurfaceResource_ReadBackBufferSize.cpp
// FUNCTION: 0x0045D9D0
void Renderer::IFBGenericSurfaceResource::ReadBackBufferSize()
{
    D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *s = m->GetCurrentDriver();
    backBufferSettings = s->GetDisplaySettings();
    width = backBufferSettings.width;
    height = backBufferSettings.height;
    surfaceFormat = 3;
}

// From
// src/Rendering/0x0045DA20_Renderer_IFBGenericSurfaceResource_ParseSize.cpp
// FUNCTION: 0x0045DA20
int Renderer::IFBGenericSurfaceResource::ParseSize(const wchar_t *text, float *scale)
{
    static const wchar_t *s_sizeSeparators = L" \t/+*-";
    *scale = -1.0f;
    unsigned len = wcslen(text);
    if (len < 0xb)
    {
        return _wtoi(text);
    }
    unsigned count = len;
    if (len >= 0x7f)
    {
        count = 0x7f;
    }
    wcsncpy(s_buffer, text, count);
    const wchar_t *delimiters = s_sizeSeparators;
    int result = 0;
    s_buffer[count] = 0;
    wchar_t *tok = wcstok(s_buffer, delimiters);
    if (_wcsicmp(tok, L"backbuffer_width") == 0)
    {
        result = backBufferSettings.width;
        *scale = 1.0f;
    }
    else if (_wcsicmp(tok, L"backbuffer_height") == 0)
    {
        result = backBufferSettings.height;
        *scale = 1.0f;
    }
    if (len > wcslen(tok))
    {
        wcschr(text, L'+');
        wcschr(text, L'-');
        const wchar_t *star = wcschr(text, L'*');
        if (star != 0)
        {
            int v = _wtoi(text + (star - text) + 1);
            float f = (float)(unsigned)v;
            *scale = f;
            return v * result;
        }
        const wchar_t *slash = wcschr(text, L'/');
        if (slash != 0)
        {
            int v = _wtoi(text + (slash - text) + 1);
            if (v != 0)
            {
                float f = (float)(unsigned)v;
                float inv = 1.0f / f;
                *scale = inv;
                float r = (float)(unsigned)result;
                return (unsigned int)(r * inv);
            }
        }
    }
    return result;
}

// From
// src/Rendering/0x0045DBF0_Renderer_IFBGenericSurfaceResource_SetAttribute.cpp
// FUNCTION: 0x0045DBF0
void Renderer::IFBGenericSurfaceResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"width") == 0)
    {
        width = ParseSize(value, &widthScale);
    }
    else if (_wcsicmp(name, L"height") == 0)
    {
        height = ParseSize(value, &heightScale);
    }
    else if (_wcsicmp(name, L"format") == 0)
    {
        int fmt = 3;
        if (_wcsicmp(value, L"a16b16g16r16") == 0)
            fmt = 0xb;
        if (_wcsicmp(value, L"a16b16g16r16f") == 0)
            fmt = 0x21;
        else if (_wcsicmp(value, L"a32b32g32r32f") == 0)
            fmt = 0x24;
        else if (_wcsicmp(value, L"g16r16") == 0)
            fmt = 9;
        else if (_wcsicmp(value, L"g16r16f") == 0)
            fmt = 0x20;
        else if (_wcsicmp(value, L"g32r32f") == 0)
            fmt = 0x23;
        else if (_wcsicmp(value, L"r32f") == 0)
            fmt = 0x22;
        else if (_wcsicmp(value, L"r8g8b8") == 0)
            fmt = 2;
        else if (_wcsicmp(value, L"l8") == 0)
            fmt = 0xc;
        surfaceFormat = fmt;
    }
}

// From src/Rendering/0x0045DD80_Renderer_FBRenderTargetResource_InitFields.cpp
// FUNCTION: 0x0045DD80
void Renderer::FBRenderTargetResource::InitFields()
{
    configurationFlags = 0;
    depthFormat = 0x1b;
    renderTarget = 0;
}

// From src/Rendering/0x0045DD90_Renderer_FBRenderTargetResource_SetFormat.cpp
// FUNCTION: 0x0045DD90
void Renderer::FBRenderTargetResource::SetFormat(int format)
{
    configurationFlags |= 1;
    surfaceFormat = format;
}

// From src/Rendering/0x0045DDA0_Renderer_FBRenderTargetResource_SetDepthFormat.cpp
// FUNCTION: 0x0045DDA0
void Renderer::FBRenderTargetResource::SetDepthFormat(int format)
{
    configurationFlags |= 2;
    depthFormat = format;
}

// From src/Rendering/0x0045DDB0_Renderer_FBRenderTargetResource_ReleaseTexture.cpp
// FUNCTION: 0x0045DDB0
void Renderer::FBRenderTargetResource::ReleaseTexture()
{
    if (renderTarget != 0 && ownsRenderTarget == 1)
    {
        Graphics::GetSubmitDriver()->DestroyRenderTarget(renderTarget);
    }
    renderTarget = 0;
    ownsRenderTarget = 0;
}

// From src/Rendering/0x0045DDE0_Renderer_FBFloat32Resource_SetAttribute.cpp
// FUNCTION: 0x0045DDE0
void Renderer::FBFloat32Resource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    const wchar_t *nm = name;
    if (_wcsicmp(nm, L"value") == 0)
    {
        float v = (float)_wtof(value);
        this->value = v;
        float d = rangeMin - rangeMax;
        if (fabsf(d) > 9.999999974752427e-07f)
        {
            float c;
            if (v <= rangeMin)
                c = rangeMin;
            else if (rangeMax <= v)
                c = rangeMax;
            else
                c = v;
            dirty = true;
            this->value = c;
        }
        else
        {
            dirty = true;
        }
        return;
    }
    int ret = _wcsicmp(name, L"expose");
    if (ret == 0)
    {
        bool b = false;
        int mode = ret + 2;
        if (_wcsicmp(value, L"true") == 0)
        {
            b = true;
        }
        else if (_wcsicmp(value, L"numeric") == 0)
        {
            b = true;
            mode = 0;
        }
        else if (_wcsicmp(value, L"slider") == 0)
        {
            b = true;
            mode = 1;
        }
        exposed = b;
        exposeMode = mode;
        return;
    }
    if (_wcsicmp(name, L"animatable") == 0)
    {
        bool b = false;
        if (_wcsicmp(value, L"true") == 0)
            b = true;
        animatable = b;
        return;
    }
    if (_wcsicmp(name, L"range") == 0)
    {
        swscanf(value, L"%f %f", &rangeMin, &rangeMax);
    }
}

// From src/Rendering/0x0045DF70_Renderer_FBEclipseResource_SetAttribute.cpp
// FUNCTION: 0x0045DF70
void Renderer::FBEclipseResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"value") == 0)
    {
        this->engineValue = 4;
        if (_wcsicmp(value, L"backbuffer_width") == 0)
            this->engineValue = 0;
        if (_wcsicmp(value, L"backbuffer_height") == 0)
            this->engineValue = 1;
        if (_wcsicmp(value, L"effect_time") == 0)
            this->engineValue = 2;
        if (_wcsicmp(value, L"scene_focalplane") == 0)
            this->engineValue = 3;
        if (this->engineValue != 4)
        {
            this->dirty = 1;
            return;
        }
        return;
    }
    if (_wcsicmp(name, L"expose") == 0)
    {
        if (_wcsicmp(value, L"true") == 0)
        {
            this->exposed = 1;
            this->exposeMode = 0;
            return;
        }
        this->exposed = 0;
        return;
    }
    if (_wcsicmp(name, L"range") == 0)
    {
        swscanf(value, L"%f %f", &this->range[0], &this->range[1]);
    }
}

// From src/Rendering/0x0045E080_Renderer_FBBackbufferResource_SetAttribute.cpp
// FUNCTION: 0x0045E080
void Renderer::FBBackbufferResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"index") == 0)
    {
        this->sizeClass = _wtoi(value);
        this->dirty = 1;
    }
}

// From src/Rendering/0x0045E0C0_FloatRamp_Begin.cpp
// FUNCTION: 0x0045E0C0
void FloatRamp::Begin(float *from, float *to, float duration)
{
    this->from = *from;
    this->to = *to;
    this->duration = duration;
    float zero = 0.0f;
    this->elapsed = zero;
    if (duration > zero)
    {
        this->current = *from;
        this->active = 1;
        return;
    }
    this->current = *to;
    this->active = 0;
}

// From
// src/Rendering/0x0045E110_Renderer_FBVector4fResource_FBVector4fResource.cpp
// FUNCTION: 0x0045E110
Renderer::FBVector4fResource::FBVector4fResource(const ECBase::ECString &name) : FrameBufferResource(name, 4)
{
    int tmp[4];
    ((Math::VectorUA4f *)vecRaw)->Math::VectorUA4f::VectorUA4f(*new (tmp) Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
}

// From src/Rendering/0x0045E190_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045E190
::Renderer::FBIBindTarget::FBIBindTarget(FBRenderTargetResource *target, int slot, int viewportMode)
    : FrameBufferInstruction(10)
{
    if (target == 0 || target->dirty != 0)
    {
        this->slot = slot;
        this->target = target;
        scaleViewport = viewportMode == 1;
        if (viewportMode == 1 || viewportMode == 2)
        {
            viewport = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver())->CreateViewport();
            Graphics::RenderTarget *s = target->renderTarget;
            D3DDriver::D3DViewport *in = static_cast<D3DDriver::D3DViewport *>(s->viewport);
            unsigned w = s->GetWidth();
            unsigned h = s->GetHeight();
            float sy = ::Renderer::FrameBufferEffects::s_viewportScaleY;
            unsigned mh = ::Renderer::FrameBufferEffects::s_mainHeight;
            float sx = ::Renderer::FrameBufferEffects::s_viewportScaleX;
            unsigned mrh = g_mainRenderTarget->GetHeight();
            unsigned mw = ::Renderer::FrameBufferEffects::s_mainWidth;
            unsigned mrw = g_mainRenderTarget->GetWidth();
            viewport->Set((unsigned)(((float)mw / (float)mrw) * (float)w),
                          (unsigned)(((float)mh / (float)mrh) * (float)h), (unsigned)((float)w * sx),
                          (unsigned)((float)h * sy), in->GetY(), in->GetMax());
        }
        else
        {
            viewport = 0;
        }
        enabled = true;
    }
}

// From src/Rendering/0x0045E410_Renderer_FBIBindTarget_Execute.cpp
// FUNCTION: 0x0045E410
void ::Renderer::FBIBindTarget::Execute()
{
    if (enabled == 0)
    {
        return;
    }
    if (target != 0)
    {
        Graphics::RenderTarget *first = target->renderTarget;
        SetRenderTarget(first, slot);
        Graphics::RenderTarget *view = target->renderTarget;
        Graphics::GraphicsDriver *g = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        D3DDriver::D3DViewport *o = static_cast<D3DDriver::D3DViewport *>(view->viewport);
        if (scaleViewport)
        {
            unsigned b = view->GetWidth();
            unsigned c = view->GetHeight();
            float sy = FrameBufferEffects::s_viewportScaleY;
            unsigned mh = FrameBufferEffects::s_mainHeight;
            float sx = FrameBufferEffects::s_viewportScaleX;
            unsigned d = g_mainRenderTarget->GetHeight();
            unsigned mw = FrameBufferEffects::s_mainWidth;
            unsigned e = g_mainRenderTarget->GetWidth();

            viewport->Set((unsigned)(((float)mw / (float)e) * (float)b), (unsigned)(((float)mh / (float)d) * (float)c),
                          (unsigned)((float)b * sx), (unsigned)((float)c * sy), o->GetY(), o->GetMax());
        }
        if (viewport != 0)
        {
            g->ApplyViewport(viewport);
        }
        else
        {
            g->ApplyViewport(o);
        }
        return;
    }
    SetRenderTarget(0, slot);
}

// From src/Rendering/0x0045E650_Renderer_FBIBindTarget_Refresh.cpp
// FUNCTION: 0x0045E650
void ::Renderer::FBIBindTarget::Refresh()
{
    FBRenderTargetResource *owner = target;
    if (owner)
    {
        Graphics::RenderTarget *s = owner->renderTarget;
        if (viewport)
        {
            float sy = FrameBufferEffects::s_viewportScaleY;
            float sx = FrameBufferEffects::s_viewportScaleX;
            unsigned h = FrameBufferEffects::s_mainHeight;
            unsigned a = g_mainRenderTarget->GetHeight();
            unsigned w = FrameBufferEffects::s_mainWidth;
            unsigned b = g_mainRenderTarget->GetWidth();
            viewport->Set((unsigned)((float)s->GetWidth() * ((float)w / (float)b)),
                          (unsigned)((float)s->GetHeight() * ((float)h / (float)a)), (unsigned)((float)s->GetWidth() * sx),
                          (unsigned)((float)s->GetHeight() * sy), static_cast<D3DDriver::D3DViewport *>(viewport)->GetY(),
                          static_cast<D3DDriver::D3DViewport *>(viewport)->GetMax());
        }
    }
}

// From
// src/Rendering/0x0045E820_Renderer_FBIBindBackBuffer_FBIBindBackBuffer.cpp
// FUNCTION: 0x0045E820
Renderer::FBIBindBackBuffer::FBIBindBackBuffer(int viewportMode) : FrameBufferInstruction(9)
{
    this->field_0xD = viewportMode == 1;
    this->field_0x10 = 0;
    if (viewportMode == 1 || viewportMode == 2)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        this->field_0x10 = drv->CreateViewport();
        float fVar8 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetMax();
        float fVar9 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetY();
        float fVar3 = ::Renderer::FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar6 = g_mainRenderTarget->GetHeight();
        float fVar2 = ::Renderer::FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar7 = g_mainRenderTarget->GetWidth();
        this->field_0x10->Set(::Renderer::FrameBufferEffects::s_mainWidth, ::Renderer::FrameBufferEffects::s_mainHeight,
                              (unsigned int)((float)iVar7 * fVar2), (unsigned int)((float)iVar6 * fVar3), fVar9, fVar8);
    }
    this->enabled = 1;
}

// From src/Rendering/0x0045E9D0_Renderer_FBIBindBackBuffer_Execute.cpp
// FUNCTION: 0x0045E9D0
void Renderer::FBIBindBackBuffer::Execute()
{
    if (this->enabled == 0)
    {
        return;
    }
    ::Renderer::BindMainRenderTarget(this->field_0x10 == 0);
    if (this->field_0xD != 0)
    {
        float fVar7 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetMax();
        float fVar8 = static_cast<D3DDriver::D3DViewport *>(g_mainRenderTarget->viewport)->GetY();
        float fVar3 = FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar4 = g_mainRenderTarget->GetHeight();
        float fVar2 = FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar5 = g_mainRenderTarget->GetWidth();
        this->field_0x10->Set(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                              (unsigned int)((float)iVar5 * fVar2), (unsigned int)((float)iVar4 * fVar3), fVar8, fVar7);
    }
    if (this->field_0x10 != 0)
    {
        Graphics::GraphicsDriver *p = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        p->ApplyViewport(this->field_0x10);
    }
}

// From src/Rendering/0x0045EB20_Renderer_FBIBindBackBuffer_Refresh.cpp
// FUNCTION: 0x0045EB20
void Renderer::FBIBindBackBuffer::Refresh()
{
    if (field_0x10 != 0)
    {
        float sy = FrameBufferEffects::s_viewportScaleY;
        unsigned int h = g_mainRenderTarget->GetHeight();
        float sx = FrameBufferEffects::s_viewportScaleX;
        unsigned int w = g_mainRenderTarget->GetWidth();
        int mh = FrameBufferEffects::s_mainHeight;
        int mw = FrameBufferEffects::s_mainWidth;
        field_0x10->Set(mw, mh, (unsigned int)((float)w * sx), (unsigned int)((float)h * sy),
                        static_cast<D3DDriver::D3DViewport *>(field_0x10)->GetY(),
                        static_cast<D3DDriver::D3DViewport *>(field_0x10)->GetMax());
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void Renderer::FrameBufferInstruction::Refresh()
{
}

// From src/Rendering/0x0045EC30_Renderer_FBRenderTargetResource_ApplyProperties.cpp
// FUNCTION: 0x0045EC30
bool Renderer::FBRenderTargetResource::ApplyProperties(const wchar_t *name)
{
    ECBase::ECString s(name);
    if (static_cast<unsigned char>(FBEclipseResource::IsRegistered(&s)))
    {
        Multithreading::SynchSafePointer<Graphics::Texture> *shared =
            static_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(GetSharedTarget(&s));
        Graphics::TextureInternal *a = shared->Get()->GetNativeTexture();
        width = a->GetWidth();
        height = a->GetHeight();
        SetFormat(a->vf2C());
        dirty = 1;
        return true;
    }
    return false;
}

// From src/Rendering/0x0045ED20_Renderer_FBRenderTargetResource_SetTextureParam8.cpp
// FUNCTION: 0x0045ED20
void Renderer::FBRenderTargetResource::SetTextureParam8(float value)
{
    if (renderTarget)
    {
        ((float *)renderTarget)[2] = value;
    }
}

// From src/Rendering/0x0045ED40_Renderer_FBRenderTargetResource_SetTextureParamC.cpp
// FUNCTION: 0x0045ED40
void Renderer::FBRenderTargetResource::SetTextureParamC(float value)
{
    if (renderTarget != 0)
    {
        ((float *)renderTarget)[3] = value;
    }
}

// From src/Rendering/0x0045ED60_Renderer_FBRenderTargetResource_SetAutoClear.cpp
// FUNCTION: 0x0045ED60
void Renderer::FBRenderTargetResource::SetAutoClear(float *color)
{
    configurationFlags |= 0x80;
    (*(Color4 *)&autoClearColor) = *(Color4 *)color;
}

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
        FrameBufferEffect *effect = AtOrDefault(requirements, i);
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
        return stages[index];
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
        if (AtOrDefault(*d, index) == effect)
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
        AtOrDefault(requirements, i)->RemoveDependent(this);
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
        FrameBufferEffect *req = AtOrDefault(requirements, i);
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do
        {
            if (j < dcount)
            {
                FrameBufferEffect *d = AtOrDefault(req->dependents, j);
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
        FBICopyBackbufferToTarget *created = new FBICopyBackbufferToTarget(static_cast<FBRenderTargetResource *>(dst));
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
            new FBICopyTargetToTarget(static_cast<FBRenderTargetResource *>(src),
                                      static_cast<FBRenderTargetResource *>(dst), mode);
        instruction = reinterpret_cast<FrameBufferInstruction *>(created);
    }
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


namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);

}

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
            FBRenderTargetResource *target = static_cast<FBRenderTargetResource *>(GetPreallocatedResource(slot));
            instruction = new FBIBindTarget(target, slot, viewport);
            g_pendingFBBind = target;
        }
        else
        {
            instruction = new FBIBindTarget(static_cast<FBRenderTargetResource *>(resource), slot, viewport);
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

// FUNCTION: 0x00461990
Renderer::FrameBufferResource *__cdecl Renderer::CreateFrameBufferResource(const wchar_t *name, int kind)
{
    FrameBufferResource *pvVar2 = 0;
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

// From src/Rendering/0x00461B30_Renderer_FBRenderTargetResource_AdoptShared.cpp
// FUNCTION: 0x00461B30
void Renderer::FBRenderTargetResource::AdoptShared(void *sharedHandle)
{
    Multithreading::SynchSafePointer<Graphics::Texture> *shared =
        static_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(sharedHandle);
    if (shared->target != 0)
    {
        Graphics::Texture *tex = shared->Get();
        if (tex->GetType() == 1)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
            void *native = shared->Get()->GetNativeTexture();
            renderTarget = dev->CreateTextureRenderTarget(native, 0, depthFormat);
            textureHandle = *(const Multithreading::SynchSafePointer<int> *)sharedHandle;
            unsigned uVar4 = renderTarget->GetWidth();
            unsigned uVar5 = renderTarget->GetHeight();
            configurationFlags |= 8;
            height = uVar5;
            width = uVar4;
            renderTarget->viewport->Set(0, 0, uVar4, uVar5, 0.0f, 1.0f);
            renderTarget->widthScale = widthScale;
            renderTarget->heightScale = heightScale;
            ownsRenderTarget = 1;
            dirty = 1;
        }
    }
}

static __forceinline void AssignTargetCanon(Renderer::FBRenderTargetResource *self, TexManager::TextureManager *tm,
                                            const ECBase::ECString &n, unsigned char fB, unsigned char fA)
{
    int mode = self->surfaceFormat;
    int targetHeight = self->height;
    int targetWidth = self->width;
    *reinterpret_cast<TexManager::TextureManager::TexturePtr *>(&self->textureHandle) =
        tm->CreateRenderTarget(&n, targetWidth, targetHeight, 1, mode, fB, fA, 0);
}

// From src/Rendering/0x00461C00_Renderer_FBRenderTargetResource_Create.cpp
// FUNCTION: 0x00461C00
bool Renderer::FBRenderTargetResource::Create()
{
    if (!(configurationFlags & 8))
    {
        if (configurationFlags & 0x10)
        {
            if ((unsigned char)::Renderer::FBEclipseResource::IsRegistered(&GetName()))
            {
                AdoptShared(::Renderer::GetSharedTarget(&GetName()));
                return *(bool *)&dirty;
            }
        }
        if ((configurationFlags & 3) == 0)
        {
            return false;
        }
        ReleaseTexture();
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        unsigned flags = configurationFlags;
        unsigned char fB = (unsigned char)((flags >> 1) & 1);
        unsigned char fA = (unsigned char)((flags >> 2) & 1);
        unsigned cnt = s_anonymousCount;
        s_anonymousCount = cnt + 1;
        AssignTargetCanon(this, tm, (GetName() + L"_FBE") + (unsigned long)cnt, fB, fA);
        if (textureHandle.target != 0)
        {
            Graphics::TextureInternal *o =
                reinterpret_cast<Graphics::Texture *>(textureHandle.Get())->GetNativeTexture();
            if (o != 0)
            {
                renderTarget = static_cast<Graphics::RenderTarget *>(o->GetNativeTexture());
            }
        }
        if (renderTarget != 0)
        {
            dirty = true;
            GetViewport(renderTarget)->Set(0, 0, renderTarget->GetWidth(), renderTarget->GetHeight(), 0.0f, 1.0f);
            renderTarget->widthScale = widthScale;
            renderTarget->heightScale = heightScale;
        }
        if (configurationFlags & 0x10)
        {
            RegisterSharedTarget(GetName(), &textureHandle);
        }
        if (dirty && (configurationFlags & 0x80) != 0)
        {
            AddClearedResource(this);
        }
    }
    return *(bool *)&dirty;
}

// From src/Rendering/0x00461E10_Renderer_FBTextureResource_Create.cpp
// FUNCTION: 0x00461E10
bool Renderer::FBTextureResource::Create()
{
    if (text.size() != 0)
    {
        sp = TexManager::TextureManager::Get()->Load(text, 1, 0);
        if (sp.target != 0)
        {
            this->dirty = 1;
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0081EEB0 ECBase::ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll
