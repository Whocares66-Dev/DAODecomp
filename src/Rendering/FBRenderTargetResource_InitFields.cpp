// The original translation unit of the object 0x0045DD80..0x0045DDE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Graphics/RenderTarget.h"
#include <windows.h>
#include <sstream>
#include "Graphics/Texture.h" // verified class header (tools/adopt.py)
#include "Graphics/TextureInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DViewport.h"
#include "Math/PointUA4f.h"
#include "WideStringStream.h"

// The original passes the left operand in ECX and the return buffer on the stack.
// A VC8 single-inheritance member pointer expresses that convention.
template <class T> struct LinkedStringOperation
{
    typedef std::wstring(__cdecl *Function)(const std::wstring &, T);
    typedef std::wstring (std::wstring::*Member)(T) const;

    static __forceinline Member Bind(Function operation)
    {
        union {
            Function function;
            Member member;
        } entry;
        entry.function = operation;
        return entry.member;
    }
};

namespace Renderer
{
void *__cdecl GetSharedTarget(void *name);

struct FBTextureParam
{
    int pad0[3];
    float value;
};

} // namespace Renderer

void RemoveAutoClearTarget(void *target);

int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace Renderer
{
void *GetSharedTarget(void *name);

}

// 0x00454F20 is WideStringStream's member (WideStringStream.h), but the address
// library names it Core::WideIostreamClearAndWrite, and the reference check
// wants that name: called under it until the library takes the member's name.

namespace Core
{
class WideIostream
{
  public:
    WideStringStream *WideIostreamClearAndWrite(const wchar_t *text); // 0x00454F20
};

} // namespace Core

__forceinline Graphics::IViewport *GetViewport(Graphics::RenderTarget *s)
{
    return s->viewport;
}

namespace Renderer
{
void RegisterSharedTarget(void *name, Multithreading::SynchSafePointer<int> *handle);

void AddClearedResource(FBRenderTargetResource *effect);

} // namespace Renderer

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

// From
// src/Rendering/0x0045DDA0_Renderer_FBRenderTargetResource_SetDepthFormat.cpp
// FUNCTION: 0x0045DDA0
void Renderer::FBRenderTargetResource::SetDepthFormat(int format)
{
    configurationFlags |= 2;
    depthFormat = format;
}

// From
// src/Rendering/0x0045DDB0_Renderer_FBRenderTargetResource_ReleaseTexture.cpp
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
