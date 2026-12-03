#include "VC8StringOperations.h"
#include "Renderer/FBEclipseResource.h"
#include <math.h>
#include <map>

#include "Graphics/GraphicsDriver.h"
#include "Graphics.h" // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

namespace Renderer
{
extern WStringMap<Multithreading::SynchSafePointer<int> > s_sharedTargets;
}

extern Eclipse::IGraphicsInternal *g_graphics;

float g_sceneFocalPlane = 1000.0f;

// From src/Rendering/0x00457150_Renderer_FBEclipseResource_IsRegistered.cpp
// FUNCTION: 0x00457150
int __cdecl Renderer::FBEclipseResource::IsRegistered(void *key)
{
    return s_sharedTargets.map.find(*reinterpret_cast<const ECBase::ECString *>(key)) != s_sharedTargets.map.end();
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
        swscanf(value, L"%f %f", &this->pad34[0], &this->pad34[1]);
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
