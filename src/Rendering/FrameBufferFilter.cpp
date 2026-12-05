// The original translation unit of the object 0x0045D080..0x0045D2F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "Renderer/FBEclipseResource.h"
#include <math.h>
#include <map>
#include "Graphics/GraphicsDriver.h"
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"
#pragma hdrstop

namespace Renderer
{
extern WStringMap<Multithreading::SynchSafePointer<int> > s_sharedTargets;

}

extern Eclipse::IGraphicsInternal *g_graphics;

extern float g_sceneFocalPlane;

#include "Renderer/FBBackbufferResource.h"

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

int __cdecl _wtoi(const wchar_t *str);

#include "Renderer/FrameBufferFilter.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "MaterialObjectRef.h"

extern ECBase::ECString g_emptyString;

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
            // Integer-backed storage preserves the original EH-only cookie while
            // constructing and destroying a real, correctly aligned ECString.
            struct SemanticName
            {
                int storage[sizeof(ECBase::ECString) / sizeof(int)];
                __forceinline SemanticName(const wchar_t *text)
                {
                    ((ECBase::ECString *)storage)->ECBase::ECString::ECString(text);
                }
                __forceinline ECBase::ECString *get()
                {
                    return (ECBase::ECString *)storage;
                }
                __forceinline ~SemanticName()
                {
                    ((ECBase::ECString *)storage)->~ECString();
                }
            } s(name);
            return material->FindSemantic(*s.get());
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
