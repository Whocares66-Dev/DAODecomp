// The original translation unit of the object 0x0045DDE0..0x0045E110 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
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

float g_sceneFocalPlane = 1000.0f;

#include "Renderer/FBBackbufferResource.h"

int __cdecl _wtoi(const wchar_t *str);

#include "FloatRamp.h"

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
