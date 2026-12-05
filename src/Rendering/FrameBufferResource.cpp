// The original translation unit of the object 0x004557D0..0x004558F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "VC8StringOperations.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FBRenderTargetResource.h"

// The first derived field is at +0x2C in the resource constructors.
typedef char FrameBufferResourceSize[sizeof(Renderer::FrameBufferResource) == 0x2C ? 1 : -1];

#include "Renderer/IFBGenericSurfaceResource.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <stddef.h>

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
// src/Rendering/0x004557D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004557D0
Renderer::FrameBufferResource::FrameBufferResource(const ECBase::ECString &n, int k) : kind(k), exposeMode(2)
{
    dirty = false;
    exposed = false;
    animatable = false;
    name = n;
}

// From
// src/Rendering/0x00455860_Renderer_IFBGenericSurfaceResource_IFBGenericSurfaceResource.cpp
// FUNCTION: 0x00455860
Renderer::IFBGenericSurfaceResource::IFBGenericSurfaceResource(const ECBase::ECString &name, int kind)
    : FrameBufferResource(name, kind)
{
    widthScale = -1.0f;
    heightScale = -1.0f;
    ReadBackBufferSize();
}

// From
// src/Rendering/0x004558D0_Renderer_FrameBufferResource_FrameBufferResource.cpp
// FUNCTION: 0x004558D0 Renderer::FrameBufferResource::~FrameBufferResource

// From
// src/Rendering/0x004558E0_Renderer_IFBGenericSurfaceResource_SetFormat.cpp
// FUNCTION: 0x004558E0
void Renderer::IFBGenericSurfaceResource::SetFormat(int format)
{
    surfaceFormat = format;
}
