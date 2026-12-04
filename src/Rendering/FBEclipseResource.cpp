#include "VC8StringOperations.h"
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
