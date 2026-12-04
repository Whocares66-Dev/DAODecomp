// The original translation unit of the object 0x0045EE20..0x0045F1C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Math/VectorUA4f.h"

inline void *operator new(unsigned, int *p)
{
    return p;
}

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

int __cdecl swscanf(const wchar_t *buffer, const wchar_t *format, ...);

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
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBIAssignFloat32FromResource.h"
#include "Renderer/FrameBufferFilter.h"

extern "C" double __cdecl _wtof(const wchar_t *s);

namespace Renderer
{
extern float g_effectDeltaTime;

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
