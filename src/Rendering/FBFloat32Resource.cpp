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

// From
// src/Rendering/0x0045F180_Renderer_FBFloat32Resource_FBFloat32Resource.cpp
// FUNCTION: 0x0045F180
Renderer::FBFloat32Resource::FBFloat32Resource(const ECBase::ECString &name)
    : FrameBufferResource(name, 3), value(0.0f), rangeMin(0.0f), rangeMax(0.0f)
{
    dirty = false;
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
