// The original translation unit of the object 0x0045D8C0..0x0045DD80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/FBIDumpRenderTarget.h"
#include "VC8StringOperations.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/IFBGenericSurfaceResource.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <stddef.h>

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

wchar_t *__cdecl wcsncpy(wchar_t *dst, const wchar_t *src, size_t count);

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);

int __cdecl _wtoi(const wchar_t *string);

__forceinline unsigned length(const wchar_t *s)
{
    const wchar_t *p = s;
    const wchar_t *q = p + 1;
    wchar_t c;
    do
    {
        c = *p++;
    } while (c);
    return p - q;
}

namespace
{
typedef Renderer::IFBGenericSurfaceResource StdLayoutClass0;

typedef char StdOffset0_width[offsetof(StdLayoutClass0, width) == 0x2C ? 1 : -1];

typedef char StdOffset0_height[offsetof(StdLayoutClass0, height) == 0x30 ? 1 : -1];

typedef char StdOffset0_widthScale[offsetof(StdLayoutClass0, widthScale) == 0x34 ? 1 : -1];

typedef char StdOffset0_heightScale[offsetof(StdLayoutClass0, heightScale) == 0x38 ? 1 : -1];

typedef char StdOffset0_surfaceFormat[offsetof(StdLayoutClass0, surfaceFormat) == 0x3C ? 1 : -1];

typedef char StdOffset0_backBufferSettings[offsetof(StdLayoutClass0, backBufferSettings) == 0x40 ? 1 : -1];

} // namespace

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
    static wchar_t s_buffer[128];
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
