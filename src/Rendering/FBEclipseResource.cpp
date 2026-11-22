#include "../../include/Renderer/FBEclipseResource.h"
#include <math.h>

// Graphics.h imports a second framebuffer base declaration through this
// header. Keep that unused resource family local to its own namespace.
namespace Float32Header {
#include "Renderer/FBFloat32Resource.h"
}
#include "Graphics.h"  // verified class header (tools/adopt.py)

namespace std {
struct wstring;
}

namespace std {
template<class K, class V> struct map {
    int* find(void* out, void* key);
};
}

extern int DAT_00C1EA84;

void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
extern std::map<std::wstring, int> s_sharedTargets;
}

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

struct Vec3i {
    int x;
    int y;
    int z;
};

class GraphicsDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Vec3i vf18();
};

extern Graphics* g_graphics;

extern float g_sceneFocalPlane;

// From src/Rendering/0x00457150_Renderer_FBEclipseResource_IsRegistered.cpp
// FUNCTION: 0x00457150
int __cdecl Renderer::FBEclipseResource::IsRegistered(void* key)
{
    int iVar1 = DAT_00C1EA84;
    int iter[2];
    int* p = s_sharedTargets.find(iter, key);
    if (*p == 0 || *p != (int)&s_sharedTargets)
    {
        _invalid_parameter_noinfo();
    }
    return p[1] != iVar1;
}

// From src/Rendering/0x0045D080_Renderer_FBEclipseResource_FBEclipseResource.cpp
// FUNCTION: 0x0045D080
Renderer::FBEclipseResource::FBEclipseResource(void* name)
    : Renderer::FrameBufferResource(name, 5)
{
    this->value = 0.0f;
    this->held = false;
    this->dirty = false;
    this->engineValue = 4;
}

// From src/Rendering/0x0045DF70_Renderer_FBEclipseResource_SetAttribute.cpp
// FUNCTION: 0x0045DF70
void Renderer::FBEclipseResource::SetAttribute(wchar_t* name, wchar_t* value)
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
    if (held) {
        return;
    }
    if (event == 2) {
        int e = engineValue;
        if (e == 0) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.x;
            return;
        }
        if (e == 1) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.y;
            return;
        }
        if (e == 2) {
            value = g_graphics->unk3C + value;
            return;
        }
        if (e == 3) {
            value = g_sceneFocalPlane;
            return;
        }
        return;
    }
    if (event == 0) {
        if (engineValue == 2) {
            value = 0.0f;
        }
        int e = engineValue;
        if (e == 0) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.x;
            return;
        }
        if (e == 1) {
            Vec3i r;
            GraphicsDriver* d = (GraphicsDriver*)Graphics::GetCurrentDriver();
            r = d->vf18();
            value = (float)(unsigned)r.y;
            return;
        }
        return;
    }
    if (event == 4) {
        if (engineValue == 2) {
            value = 0.0f;
        }
    }
}
