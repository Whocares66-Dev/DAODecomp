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
#include "Renderer/EclipseUmbraCommander.h"
#include <stdlib.h>
#include <wchar.h>

#undef FindResource

extern Eclipse::IGraphicsInternal *g_graphics;
extern float g_sceneFocalPlane;
extern int g_graphicsDetailLevel;
extern ECBase::ECString g_emptyString;
extern Graphics::RenderTarget *g_mainRenderTarget;
static wchar_t s_buffer[128];
static unsigned s_anonymousCount;
Renderer::FBRenderTargetResource *g_pendingFBBind;

typedef WStringMap<Renderer::FrameBufferResource *>::Map ResourceMap;
typedef ResourceMap::_Mybase ResourceTree;

template <> Renderer::FrameBufferStage **ECBase::ECDynArray<Renderer::FrameBufferStage *>::DataOrNull();

extern template Graphics::Texture *Multithreading::SynchSafePointer<Graphics::Texture>::Get() const;
extern template void ECBase::ECDynArray<Renderer::FrameBufferEffect *>::RemoveAt(unsigned int);
extern template ECBase::ECDynArray<Renderer::FrameBufferEffect *>::ECDynArray(unsigned int);

namespace Renderer
{
extern float g_effectDeltaTime;
extern WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> > s_sharedTargets;

Multithreading::SynchSafePointer<Graphics::Texture> *__cdecl GetSharedTarget(ECBase::ECString *name);
void RegisterSharedTarget(const ECBase::ECString &name, Multithreading::SynchSafePointer<Graphics::Texture> *handle);
void AddClearedResource(FBRenderTargetResource *effect);
void SetRenderTarget(Graphics::RenderTarget *view, unsigned int slot);
void __cdecl BindMainRenderTarget(unsigned char flag);
bool __cdecl FBParseCopy(FrameBufferFilter *, FrameBufferEffect *);
FrameBufferResource *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

static inline FBRenderTargetResource *AsRenderTarget(FrameBufferResource *resource)
{
    if (resource->kind == FrameBufferResource::KindRenderTarget)
        return static_cast<FBRenderTargetResource *>(resource);
    return 0;
}

static inline int BackbufferIndex(const FrameBufferResource *resource)
{
    return static_cast<const FBBackbufferResource *>(resource)->sizeClass;
}

static inline FrameBufferResource *ResolveTarget(FrameBufferResource *r)
{
    switch (r->kind)
    {
    case FrameBufferResource::KindRenderTarget:
        return r;
    case FrameBufferResource::KindBackbuffer: {
        int index = BackbufferIndex(r);
        return GetPreallocatedResource(index);
    }
    default:
        return 0;
    }
}
} // namespace Renderer

inline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

// FUNCTION: 0x0045D070 Renderer::FrameBufferInstruction::~FrameBufferInstruction

// From
// src/Rendering/0x0045D080_Renderer_FBEclipseResource_FBEclipseResource.cpp
// FUNCTION: 0x0045D080
Renderer::FBEclipseResource::FBEclipseResource(const ECBase::ECString &name)
    : ::Renderer::FrameBufferResource(name, FrameBufferResource::KindEclipse)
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
    : FrameBufferResource(name, FrameBufferResource::KindBackbuffer)
{
    this->sizeClass = sizeClass;
}

// From
// src/Rendering/0x0045D110_Renderer_FrameBufferFilter_GetFloatParameter.cpp
// FUNCTION: 0x0045D110
float *Renderer::FrameBufferFilter::GetFloatParameter(const ECBase::ECString *name)
{
    if (enabled)
        return material->GetFloatParameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D130_Renderer_FrameBufferFilter_GetVector4Parameter.cpp
// FUNCTION: 0x0045D130
Math::VectorUA4f *Renderer::FrameBufferFilter::GetVector4Parameter(const ECBase::ECString *name)
{
    if (enabled)
        return material->GetVector4Parameter(name);
    return 0;
}

// From
// src/Rendering/0x0045D150_Renderer_FrameBufferFilter_GetTextureParameter.cpp
// FUNCTION: 0x0045D150
Multithreading::SynchSafePointer<Graphics::Texture> *Renderer::FrameBufferFilter::GetTextureParameter(
    const ECBase::ECString *name)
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
float *Renderer::FrameBufferFilter::SetFloatParameter(const ECBase::ECString *name, float initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetFloatParameter(*name, &initial, false);
        return material->GetFloatParameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1B0_Renderer_FrameBufferFilter_SetVector4Parameter.cpp
// FUNCTION: 0x0045D1B0
Math::VectorUA4f *Renderer::FrameBufferFilter::SetVector4Parameter(const ECBase::ECString *name,
                                                                   const Math::VectorUA4f *initial)
{
    if (enabled && ownsMaterial)
    {
        material->SetParameter(*name, *initial, 0);
        return material->GetVector4Parameter(name);
    }
    return 0;
}

// From
// src/Rendering/0x0045D1F0_Renderer_FrameBufferFilter_SetTextureParameter.cpp
// FUNCTION: 0x0045D1F0
Multithreading::SynchSafePointer<Graphics::Texture> *Renderer::FrameBufferFilter::SetTextureParameter(
    const ECBase::ECString &name, Multithreading::SynchSafePointer<Graphics::Texture> *texture_handle)
{
    if (enabled && ownsMaterial)
    {
        material->SetTextureParameterFromHandle(&name, texture_handle);
        return material->GetTextureParameter(&name);
    }
    return 0;
}

// From src/Rendering/0x0045D230_Renderer_FrameBufferFilter_FindSemantic.cpp
// FUNCTION: 0x0045D230
Graphics::MaterialSemantic *Renderer::FrameBufferFilter::FindSemantic(wchar_t *name)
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
bool __cdecl BindTargetToFilter(FrameBufferFilter *filter, FBRenderTargetResource *resource, wchar_t *param)
{
    if (filter && resource && resource->dirty && param && resource->kind == FrameBufferResource::KindRenderTarget)
    {
        ECBase::ECString s(param);
        if (filter->GetTextureParameter(&s) != 0)
        {
        }
        else
        {
            filter->SetTextureParameter(s, &resource->textureHandle);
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
    : FrameBufferInstruction(AssignFloat32ToResource)
{
    if (resource->kind != FrameBufferResource::KindFloat32)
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
    : FrameBufferInstruction(AssignFloat32)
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
Renderer::FBIAssignEclipseParameter::FBIAssignEclipseParameter(FBEclipseResource *resource, FrameBufferFilter *filter,
                                                               wchar_t *param)
    : FrameBufferInstruction(AssignEclipseParameter)
{
    if (filter != 0 && resource != 0 && param != 0 && resource->dirty != 0)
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
Renderer::FBIAssignVector4fFromResource::FBIAssignVector4fFromResource(FBVector4fResource *resource,
                                                                       FrameBufferFilter *filter, wchar_t *param)
    : FrameBufferInstruction(AssignVector4fFromResource)
{
    if (filter != 0 && resource != 0 && param != 0)
    {
        ECBase::ECString name(param);
        this->source = resource;
        this->dest = filter->GetVector4Parameter(&name);
        if (this->dest == 0)
        {
            const Math::VectorUA4f *init = &this->source->value;
            this->dest = filter->SetVector4Parameter(&name, init);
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
        *this->dest = this->source->value;
    }
}

// From
// src/Rendering/0x0045D6F0_Renderer_FBICopyTargetToTarget_FBICopyTargetToTarget.cpp
// FUNCTION: 0x0045D6F0
Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget(FBRenderTargetResource *source,
                                                       FBRenderTargetResource *destination, int filter)
    : FrameBufferInstruction(CopyTargetToTarget)
{
    if (source && destination && source->dirty && destination->dirty)
    {
        dst = destination;
        src = source;
        filterMode = filter;
        enabled = true;
    }
}

// From src/Rendering/0x0045D740_Renderer_FBICopyTargetToTarget_Execute.cpp
// FUNCTION: 0x0045D740
void Renderer::FBICopyTargetToTarget::Execute()
{
    if (this->enabled)
    {
        Graphics::GraphicsDriver *drv = D3DDriver::GetCurrentDriver();
        drv->StretchRect(src->renderTarget, dst->renderTarget, 0, 0, filterMode);
    }
}

// From
// src/Rendering/0x0045D780_Renderer_FBICopyBackbufferToTarget_FBICopyBackbufferToTarget.cpp
// FUNCTION: 0x0045D780
Renderer::FBICopyBackbufferToTarget::FBICopyBackbufferToTarget(FBRenderTargetResource *target)
    : FrameBufferInstruction(CopyBackbufferToTarget)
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
        Graphics::GraphicsDriver *drv = D3DDriver::GetCurrentDriver();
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

// From src/Rendering/0x0045D850_Renderer_FBIRunSemantic_FBIRunSemantic.cpp
// FUNCTION: 0x0045D850
::Renderer::FBIRunSemantic::FBIRunSemantic(FrameBufferFilter *filter, Graphics::MaterialSemantic *semantic,
                                           FBRenderTargetResource *target)
    : FrameBufferInstruction(RunSemantic)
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
        ::Renderer::FBRenderTargetResource *t = this->target;
        if (t != 0)
        {
            t->renderTarget->vf18();
        }
    }
}

// From
// src/Rendering/0x0045D8C0_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D8C0
Renderer::FBIDumpRenderTarget::FBIDumpRenderTarget(FBRenderTargetResource *target, ECBase::ECString *path)
    : FrameBufferInstruction(DumpRenderTarget)
{
    if (target != 0)
    {
        this->target = target;
        this->name = *path;
        this->enabled = 1;
    }
}

// From
// src/Rendering/0x0045D950_Renderer_FBIDumpRenderTarget_FBIDumpRenderTarget.cpp
// FUNCTION: 0x0045D950
Renderer::FBIDumpRenderTarget::~FBIDumpRenderTarget()
{
}

// FUNCTION: 0x0045D9B0 Renderer::FBIDumpRenderTarget::`scalar deleting destructor'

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
    unsigned result = 0;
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
            const unsigned offset = star - text;
            const unsigned multiplier = _wtoi(text + offset + 1);
            *scale = multiplier;
            return multiplier * result;
        }
        const wchar_t *slash = wcschr(text, L'/');
        if (slash != 0)
        {
            const unsigned offset = slash - text;
            const unsigned divisor = _wtoi(text + offset + 1);
            if (divisor != 0)
            {
                const float inverse = 1.0f / divisor;
                *scale = inverse;
                const unsigned pixels = result * inverse;
                return pixels;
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
        float v = _wtof(value);
        this->value = v;
        float d = rangeMin - rangeMax;
        if (fabsf(d) > Math::EPSILON)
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
Renderer::FBVector4fResource::FBVector4fResource(const ECBase::ECString &name)
    : FrameBufferResource(name, FrameBufferResource::KindVector4f)
{
    value = Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f);
}

static inline unsigned ViewportOffset(float offset, float mainSize, float targetSize)
{
    return (offset / mainSize) * targetSize;
}

static inline unsigned ScaledViewportSize(float size, float scale)
{
    return size * scale;
}

// From src/Rendering/0x0045E190_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045E190
::Renderer::FBIBindTarget::FBIBindTarget(FBRenderTargetResource *target, int slot, int viewportMode)
    : FrameBufferInstruction(BindTarget)
{
    if (target == 0 || target->dirty != 0)
    {
        this->slot = slot;
        this->target = target;
        scaleViewport = viewportMode == 1;
        if (viewportMode == 1 || viewportMode == 2)
        {
            viewport = D3DDriver::GetCurrentDriver()->CreateViewport();
            Graphics::RenderTarget *surface = target->renderTarget;
            Graphics::IViewport *sourceViewport = surface->viewport;
            const unsigned width = surface->GetWidth();
            const unsigned height = surface->GetHeight();
            const float scaleY = FrameBufferEffects::s_viewportScaleY;
            const unsigned mainHeight = FrameBufferEffects::s_mainHeight;
            const float scaleX = FrameBufferEffects::s_viewportScaleX;
            const unsigned mainTargetHeight = g_mainRenderTarget->GetHeight();
            const unsigned mainWidth = FrameBufferEffects::s_mainWidth;
            const unsigned mainTargetWidth = g_mainRenderTarget->GetWidth();
            viewport->Set(ViewportOffset(mainWidth, mainTargetWidth, width),
                          ViewportOffset(mainHeight, mainTargetHeight, height), ScaledViewportSize(width, scaleX),
                          ScaledViewportSize(height, scaleY), sourceViewport->GetY(), sourceViewport->GetMax());
        }
        else
        {
            viewport = 0;
        }
        enabled = true;
    }
}

// FUNCTION: 0x0045E3F0 Renderer::FBIBindTarget::`scalar deleting destructor'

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
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        Graphics::IViewport *sourceViewport = view->viewport;
        if (scaleViewport)
        {
            const unsigned width = view->GetWidth();
            const unsigned height = view->GetHeight();
            const float scaleY = FrameBufferEffects::s_viewportScaleY;
            const unsigned mainHeight = FrameBufferEffects::s_mainHeight;
            const float scaleX = FrameBufferEffects::s_viewportScaleX;
            const unsigned mainTargetHeight = g_mainRenderTarget->GetHeight();
            const unsigned mainWidth = FrameBufferEffects::s_mainWidth;
            const unsigned mainTargetWidth = g_mainRenderTarget->GetWidth();

            viewport->Set(ViewportOffset(mainWidth, mainTargetWidth, width),
                          ViewportOffset(mainHeight, mainTargetHeight, height), ScaledViewportSize(width, scaleX),
                          ScaledViewportSize(height, scaleY), sourceViewport->GetY(), sourceViewport->GetMax());
        }
        if (viewport != 0)
        {
            driver->ApplyViewport(viewport);
        }
        else
        {
            driver->ApplyViewport(sourceViewport);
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
        Graphics::RenderTarget *surface = owner->renderTarget;
        if (viewport)
        {
            const float scaleY = FrameBufferEffects::s_viewportScaleY;
            const float scaleX = FrameBufferEffects::s_viewportScaleX;
            const unsigned mainHeight = FrameBufferEffects::s_mainHeight;
            const unsigned mainTargetHeight = g_mainRenderTarget->GetHeight();
            const unsigned mainWidth = FrameBufferEffects::s_mainWidth;
            const unsigned mainTargetWidth = g_mainRenderTarget->GetWidth();
            viewport->Set(
                static_cast<unsigned>(surface->GetWidth() * (static_cast<float>(mainWidth) / mainTargetWidth)),
                static_cast<unsigned>(surface->GetHeight() * (static_cast<float>(mainHeight) / mainTargetHeight)),
                static_cast<unsigned>(surface->GetWidth() * scaleX),
                static_cast<unsigned>(surface->GetHeight() * scaleY), viewport->GetY(), viewport->GetMax());
        }
    }
}

// From
// src/Rendering/0x0045E820_Renderer_FBIBindBackBuffer_FBIBindBackBuffer.cpp
// FUNCTION: 0x0045E820
Renderer::FBIBindBackBuffer::FBIBindBackBuffer(int viewportMode) : FrameBufferInstruction(BindBackBuffer)
{
    scaleViewport = viewportMode == 1;
    viewport = 0;
    if (viewportMode == 1 || viewportMode == 2)
    {
        Graphics::GraphicsDriver *driver = D3DDriver::GetCurrentDriver();
        viewport = driver->CreateViewport();
        const float maxDepth = g_mainRenderTarget->viewport->GetMax();
        const float minDepth = g_mainRenderTarget->viewport->GetY();
        const float scaleY = FrameBufferEffects::s_viewportScaleY;
        const unsigned height = g_mainRenderTarget->GetHeight();
        const float scaleX = FrameBufferEffects::s_viewportScaleX;
        const unsigned width = g_mainRenderTarget->GetWidth();
        viewport->Set(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                      ScaledViewportSize(width, scaleX), ScaledViewportSize(height, scaleY), minDepth, maxDepth);
    }
    enabled = 1;
}

// From src/Rendering/0x0045E9D0_Renderer_FBIBindBackBuffer_Execute.cpp
// FUNCTION: 0x0045E9D0
void Renderer::FBIBindBackBuffer::Execute()
{
    if (enabled == 0)
    {
        return;
    }
    BindMainRenderTarget(viewport == 0);
    if (scaleViewport)
    {
        const float maxDepth = g_mainRenderTarget->viewport->GetMax();
        const float minDepth = g_mainRenderTarget->viewport->GetY();
        const float scaleY = FrameBufferEffects::s_viewportScaleY;
        const unsigned height = g_mainRenderTarget->GetHeight();
        const float scaleX = FrameBufferEffects::s_viewportScaleX;
        const unsigned width = g_mainRenderTarget->GetWidth();
        viewport->Set(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                      ScaledViewportSize(width, scaleX), ScaledViewportSize(height, scaleY), minDepth, maxDepth);
    }
    if (viewport != 0)
    {
        Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
        driver->ApplyViewport(viewport);
    }
}

// From src/Rendering/0x0045EB20_Renderer_FBIBindBackBuffer_Refresh.cpp
// FUNCTION: 0x0045EB20
void Renderer::FBIBindBackBuffer::Refresh()
{
    if (viewport != 0)
    {
        const float scaleY = FrameBufferEffects::s_viewportScaleY;
        const unsigned height = g_mainRenderTarget->GetHeight();
        const float scaleX = FrameBufferEffects::s_viewportScaleX;
        const unsigned width = g_mainRenderTarget->GetWidth();
        const int mainHeight = FrameBufferEffects::s_mainHeight;
        const int mainWidth = FrameBufferEffects::s_mainWidth;
        viewport->Set(mainWidth, mainHeight, ScaledViewportSize(width, scaleX), ScaledViewportSize(height, scaleY),
                      viewport->GetY(), viewport->GetMax());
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
    if (FBEclipseResource::IsRegistered(&s))
    {
        Multithreading::SynchSafePointer<Graphics::Texture> *shared = GetSharedTarget(&s);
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
        renderTarget->widthScale = value;
    }
}

// From src/Rendering/0x0045ED40_Renderer_FBRenderTargetResource_SetTextureParamC.cpp
// FUNCTION: 0x0045ED40
void Renderer::FBRenderTargetResource::SetTextureParamC(float value)
{
    if (renderTarget != 0)
    {
        renderTarget->heightScale = value;
    }
}

// From src/Rendering/0x0045ED60_Renderer_FBRenderTargetResource_SetAutoClear.cpp
// FUNCTION: 0x0045ED60
void Renderer::FBRenderTargetResource::SetAutoClear(float *color)
{
    configurationFlags |= 0x80;
    autoClearColor = color;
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
    if (other != 0 && other->kind == FrameBufferResource::KindFloat32)
    {
        float from = static_cast<FBFloat32Resource *>(other)->GetValue();
        float d = value - from;
        if (fabs(d) > Math::EPSILON)
            ramp.Begin(&from, &value, duration);
    }
}

// From src/Rendering/0x0045EE20_Renderer_FBVector4fResource_SetAttribute.cpp
// FUNCTION: 0x0045EE20
void Renderer::FBVector4fResource::SetAttribute(const wchar_t *name, const wchar_t *value)
{
    if (_wcsicmp(name, L"value") == 0)
    {
        int r = swscanf(value, L"%f %f %f %f", &this->value.x, &this->value.y, &this->value.z, &this->value.w);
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
        const int source = engineValue;
        if (source == 0)
        {
            DisplaySettings settings;
            Graphics::GraphicsDriver *driver = D3DDriver::GetCurrentDriver();
            settings = driver->GetDisplaySettings();
            const unsigned width = settings.width;
            value = width;
            return;
        }
        if (source == 1)
        {
            DisplaySettings settings;
            Graphics::GraphicsDriver *driver = D3DDriver::GetCurrentDriver();
            settings = driver->GetDisplaySettings();
            const unsigned height = settings.height;
            value = height;
            return;
        }
        if (source == 2)
        {
            value = g_graphics->frameSeconds + value;
            return;
        }
        if (source == 3)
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
        const int source = engineValue;
        if (source == 0)
        {
            DisplaySettings settings;
            Graphics::GraphicsDriver *driver = D3DDriver::GetCurrentDriver();
            settings = driver->GetDisplaySettings();
            const unsigned width = settings.width;
            value = width;
            return;
        }
        if (source == 1)
        {
            DisplaySettings settings;
            Graphics::GraphicsDriver *driver = D3DDriver::GetCurrentDriver();
            settings = driver->GetDisplaySettings();
            const unsigned height = settings.height;
            value = height;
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
    if (duration > 0.0f && elapsed < duration)
    {
        elapsed += dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= 1.0f)
        {
            fraction = 1.0f;
            active = 0;
        }
        current = (to - from) * fraction + from;
    }
}

// FUNCTION: 0x0045F110 std::_Tree<std::_Tmap_traits<ECBase::ECString,Renderer::FrameBufferResource *> >::const_iterator::_Inc

// From
// src/Rendering/0x0045F180_Renderer_FBFloat32Resource_FBFloat32Resource.cpp
// FUNCTION: 0x0045F180
Renderer::FBFloat32Resource::FBFloat32Resource(const ECBase::ECString &name)
    : FrameBufferResource(name, FrameBufferResource::KindFloat32), value(0.0f), rangeMin(0.0f), rangeMax(0.0f)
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
Renderer::FBIAssignFloat32FromResource::FBIAssignFloat32FromResource(FBFloat32Resource *resource,
                                                                     FrameBufferFilter *filter, const wchar_t *param)
    : FrameBufferInstruction(AssignFloat32FromResource)
{
    if (filter != 0 && resource != 0 && param != 0)
    {
        ECBase::ECString name(param);
        source = resource;
        target = filter->GetFloatParameter(&name);
        if (target == 0)
        {
            target = filter->SetFloatParameter(&name, source->GetValue());
        }
        if (target != 0)
        {
            enabled = 1;
        }
    }
}

// From
// src/Rendering/0x0045F490_Renderer_FBIAssignFloat32FromResource_Execute.cpp
// FUNCTION: 0x0045F490
void Renderer::FBIAssignFloat32FromResource::Execute()
{
    if (enabled != 0)
    {
        *target = source->GetValue();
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
    return (stages.RawLast() - first);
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
        Graphics::RenderTarget *device = this->target->renderTarget;
        Graphics::Rect area;
        area.x = 0;
        area.y = 0;
        area.width = 0;
        area.height = 0;
        const wchar_t *file = this->name.c_str();
        device->SaveToFile(file, 2, area, 0);
    }
}

// FUNCTION: 0x0045F610
void Renderer::FrameBufferEffect::RemoveDependent(FrameBufferEffect *effect)
{
    unsigned int index = 0;
    const unsigned count = dependents.size();
    bool removed = false;
    do
    {
        if (index >= count)
        {
            return;
        }
        if (dependents[index] == effect)
        {
            removed = true;
            dependents.RemoveAt(index);
        }
        ++index;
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
        FrameBufferFilter *const *p = &filters[i];
        (*p)->Refresh();
    }
}

// FUNCTION: 0x0045F730 std::_Tree<std::_Tmap_traits<ECBase::ECString,Renderer::FrameBufferResource *> >::_Erase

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
        FrameBufferStage **p = &stages[i];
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
static inline void BeginE(RMap &m, RMap::Iterator &it)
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
void Renderer::FrameBufferEffect::BlendFrom(FrameBufferEffect *other, float duration)
{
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
        FrameBufferEffect *req = requirements[i];
        unsigned dcount = req->dependents.size();
        unsigned j = 0;
        unsigned char any = 0;
        do
        {
            if (j < dcount)
            {
                FrameBufferEffect *d = req->dependents[j];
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
        FrameBufferFilter *const *base = filters.GetData();
        const unsigned count = filters.size();
        for (unsigned i = 0; i < count; ++i)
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

// FUNCTION: 0x0045FD50 WStringMap<Renderer::FrameBufferResource *>::ClearAndDeleteValues

// FUNCTION: 0x0045FDE0 std::_Tree<std::_Tmap_traits<ECBase::ECString,Renderer::FrameBufferResource *> >::erase

// FUNCTION: 0x004600B0
void Renderer::FrameBufferEffect::Run(int event)
{
    if (enabled != 0 && minLod <= g_graphicsDetailLevel)
    {
        BroadcastEvent(event);
        FrameBufferStage **items = stages.DataOrNull();
        const int count = stages.size();
        for (int i = 0; i < count; ++i)
        {
            items[i]->Run(event);
        }
    }
}

// FUNCTION: 0x00460120 std::_Tree<std::_Tmap_traits<ECBase::ECString,Renderer::FrameBufferResource *> >::erase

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
Renderer::FrameBufferResource *Renderer::FrameBufferEffect::FindResource(const ECBase::ECString &name)
{
    ResourceMap::iterator end = resources.map.end();
    if (resources.map.find(name) != end)
    {
        return resources.map[name];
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
Renderer::FrameBufferFilter::FrameBufferFilter(const ECBase::ECString &name, const ECBase::ECString &materialName)
    : instructions(0)
{
    this->name = name;
    ownsMaterial = false;
    enabled = false;
    this->material = 0;
    if (materialName != &g_emptyString)
    {
        Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
        Graphics::MaterialObjectInstance *inst = mgr->CreateInstance(materialName);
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
bool __cdecl BindTargetToFilter(FrameBufferFilter *, FBRenderTargetResource *, wchar_t *);

#pragma strict_gs_check(on)

// From src/Rendering/0x00460590_Renderer_FBParseAssignment.cpp
// FUNCTION: 0x00460590
bool __cdecl FBParseAssignment(wchar_t *lhs, FrameBufferFilter *filter, FrameBufferEffect *effect)
{
    ECBase::ECString name(lhs);
    FrameBufferResource *resource = effect->FindResource(name);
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
        FrameBufferInstruction *ins =
            new FBIAssignFloat32ToResource(static_cast<FBFloat32Resource *>(resource), _wtof(token));
        if (ins->enabled)
        {
            filter->AddInstruction(ins);
            return true;
        }
        delete ins;
        return false;
    }
    name.Assign(token);
    resource = effect->FindResource(name);
    if (resource)
    {
        FrameBufferInstruction *ins = 0;
        switch (resource->kind)
        {
        case FrameBufferResource::KindFloat32:
            ins = new FBIAssignFloat32FromResource(static_cast<FBFloat32Resource *>(resource), filter, lhs);
            break;
        case FrameBufferResource::KindVector4f:
            ins = new FBIAssignVector4fFromResource(static_cast<FBVector4fResource *>(resource), filter, lhs);
            break;
        case FrameBufferResource::KindEclipse:
            ins = new FBIAssignEclipseParameter(static_cast<FBEclipseResource *>(resource), filter, lhs);
            break;
        case FrameBufferResource::KindRenderTarget:
            return BindTargetToFilter(filter, AsRenderTarget(resource), lhs);
        case FrameBufferResource::KindBackbuffer: {
            int index = BackbufferIndex(resource);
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
        FrameBufferInstruction *ins = new FBIAssignFloat32(filter, lhs, _wtof(token));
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
    resource = effect->FindResource(base);
    if (!resource || (resource->kind != FrameBufferResource::KindRenderTarget &&
                      resource->kind != FrameBufferResource::KindBackbuffer))
        return false;
    FBRenderTargetResource *target = 0;
    switch (resource->kind)
    {
    case FrameBufferResource::KindRenderTarget:
        target = AsRenderTarget(resource);
        break;
    case FrameBufferResource::KindBackbuffer: {
        int index = BackbufferIndex(resource);
        target = GetPreallocatedResource(index);
        break;
    }
    }
    FrameBufferInstruction *ins;
    if (!_wcsicmp(field.c_str(), L"width"))
        ins = new FBIAssignFloat32(filter, lhs, static_cast<unsigned>(target->width));
    else if (!_wcsicmp(field.c_str(), L"height"))
        ins = new FBIAssignFloat32(filter, lhs, static_cast<unsigned>(target->height));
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
    ECBase::ECString source(wcstok(0, L" \t"));
    enum CopyMode
    {
        DefaultFilter = 5,
        PointFilter = 6,
        LinearFilter = 7
    };
    CopyMode mode = DefaultFilter;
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
                mode = PointFilter;
            else if (!_wcsicmp(token, L"linear"))
                mode = LinearFilter;
            state = 2;
            break;
        }
        token = wcstok(0, L" \t");
    }
    FrameBufferInstruction *instruction;
    if (source.EqualsNoCase(L"backbuffer"))
    {
        FrameBufferResource *dst = effect->FindResource(dest);
        if (!dst)
            return false;
        if (dst->kind != FrameBufferResource::KindRenderTarget && dst->kind != FrameBufferResource::KindBackbuffer)
            return false;
        // The lookup at 0x00460BCF leaves the original destination in ESI for the constructor at 0x00460BFB.
        ResolveTarget(dst);
        D3DDriver::GetCurrentDriver()->GetDisplaySettings();
        instruction = new FBICopyBackbufferToTarget(static_cast<FBRenderTargetResource *>(dst));
    }
    else
    {
        FrameBufferResource *src = effect->FindResource(source);
        if (!src)
            return false;
        FrameBufferResource *dst = effect->FindResource(dest);
        if (!dst)
            return false;
        int srcKind = src->kind;
        int dstKind = dst->kind;
        if (srcKind != FrameBufferResource::KindRenderTarget || dstKind != FrameBufferResource::KindRenderTarget)
            return false;
        instruction = new FBICopyTargetToTarget(static_cast<FBRenderTargetResource *>(src),
                                                static_cast<FBRenderTargetResource *>(dst), mode);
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

#pragma strict_gs_check(off)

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
            resource = effect->FindResource(name);
            if (resource && resource->kind != FrameBufferResource::KindRenderTarget &&
                resource->kind != FrameBufferResource::KindBackbuffer)
                return false;
            if (resource && resource->kind == FrameBufferResource::KindBackbuffer)
            {
                slot = BackbufferIndex(resource);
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
        if (resource->kind == FrameBufferResource::KindBackbuffer)
        {
            FBRenderTargetResource *target = GetPreallocatedResource(slot);
            instruction = new FBIBindTarget(target, slot, viewport);
            g_pendingFBBind = target;
        }
        else
        {
            FBRenderTargetResource *target = static_cast<FBRenderTargetResource *>(resource);
            instruction = new FBIBindTarget(target, slot, viewport);
            g_pendingFBBind = target;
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
        Graphics::MaterialSemantic *target = filter->FindSemantic(0);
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
        Graphics::MaterialSemantic *target = filter->FindSemantic(name);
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
    FrameBufferResource *target = effect->FindResource(name);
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
    if (FBRenderTargetResource *renderTarget = AsRenderTarget(target))
    {
        FBIDumpRenderTarget *inst = new FBIDumpRenderTarget(renderTarget, &path);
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

// FUNCTION: 0x00461370 WStringMap<Renderer::FrameBufferResource *>::~WStringMap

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

// FUNCTION: 0x00461550 Renderer::FrameBufferFilter::`scalar deleting destructor'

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
    IFBGenericSurfaceResource::SetAttribute(name, value);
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
            float *p = &autoClearColor.color.r;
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

// FUNCTION: 0x00461840 Renderer::FrameBufferEffect::`scalar deleting destructor'

// From
// src/Rendering/0x00461860_Renderer_FBTextureResource_FBTextureResource.cpp
// FUNCTION: 0x00461860
Renderer::FBTextureResource::FBTextureResource(const ECBase::ECString &name)
    : FrameBufferResource(name, FrameBufferResource::KindTexture), sp(0)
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

// FUNCTION: 0x00461970 Renderer::FBTextureResource::`scalar deleting destructor'

// FUNCTION: 0x00461990
Renderer::FrameBufferResource *__cdecl Renderer::CreateFrameBufferResource(const wchar_t *name, int kind)
{
    FrameBufferResource *resource = 0;
    if (name != 0)
    {
        ECBase::ECString resourceName(name);
        switch (kind)
        {
        case FrameBufferResource::KindRenderTarget:
            resource = new FBRenderTargetResource(resourceName);
            break;
        case FrameBufferResource::KindTexture:
            resource = new FBTextureResource(resourceName);
            break;
        case FrameBufferResource::KindFloat32:
            resource = new FBFloat32Resource(resourceName);
            break;
        case FrameBufferResource::KindVector4f:
            resource = new FBVector4fResource(resourceName);
            break;
        case FrameBufferResource::KindEclipse:
            resource = new FBEclipseResource(resourceName);
            break;
        case FrameBufferResource::KindBackbuffer:
            resource = new FBBackbufferResource(resourceName, 1);
            break;
        }
    }
    return resource;
}

// From src/Rendering/0x00461B30_Renderer_FBRenderTargetResource_AdoptShared.cpp
// FUNCTION: 0x00461B30
void Renderer::FBRenderTargetResource::AdoptShared(Multithreading::SynchSafePointer<Graphics::Texture> *shared)
{
    if (shared->target != 0)
    {
        Graphics::Texture *tex = shared->Get();
        if (tex->GetType() == 1)
        {
            D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver *dev = mgr->GetCurrentDriver();
            Graphics::TextureInternal *native = shared->Get()->GetNativeTexture();
            renderTarget = dev->CreateTextureRenderTarget(native, 0, depthFormat);
            textureHandle = *shared;
            const int targetWidth = renderTarget->GetWidth();
            const int targetHeight = renderTarget->GetHeight();
            configurationFlags |= 8;
            height = targetHeight;
            width = targetWidth;
            renderTarget->viewport->Set(0, 0, targetWidth, targetHeight, 0.0f, 1.0f);
            renderTarget->widthScale = widthScale;
            renderTarget->heightScale = heightScale;
            ownsRenderTarget = 1;
            dirty = 1;
        }
    }
}

static __forceinline void CreateTargetTexture(Renderer::FBRenderTargetResource *target,
                                              TexManager::TextureManager *textures, const ECBase::ECString &name,
                                              unsigned char clear, unsigned char flagA)
{
    const int format = target->surfaceFormat;
    const int height = target->height;
    const int width = target->width;
    target->textureHandle = textures->CreateRenderTarget(name, width, height, 1, format, clear, flagA, 0);
}

// From src/Rendering/0x00461C00_Renderer_FBRenderTargetResource_Create.cpp
// FUNCTION: 0x00461C00
bool Renderer::FBRenderTargetResource::Create()
{
    if (!(configurationFlags & 8))
    {
        if (configurationFlags & 0x10)
        {
            if (::Renderer::FBEclipseResource::IsRegistered(&GetName()))
            {
                AdoptShared(::Renderer::GetSharedTarget(&GetName()));
                return dirty;
            }
        }
        if ((configurationFlags & 3) == 0)
        {
            return false;
        }
        ReleaseTexture();
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        unsigned flags = configurationFlags;
        const unsigned char clear = (flags >> 1) & 1;
        const unsigned char flagA = (flags >> 2) & 1;
        const unsigned long index = s_anonymousCount++;
        CreateTargetTexture(this, tm, (GetName() + L"_FBE") + index, clear, flagA);
        if (textureHandle.target != 0)
        {
            Graphics::TextureInternal *o = textureHandle.Get()->GetNativeTexture();
            if (o != 0)
            {
                renderTarget = o->GetNativeTexture();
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
    return dirty;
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
