// The original translation unit of the object 0x0045EC30..0x0045ED90 (tools/tu_map.py), functions in exe order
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

// From
// src/Rendering/0x0045EC30_Renderer_FBRenderTargetResource_ApplyProperties.cpp
// FUNCTION: 0x0045EC30
bool Renderer::FBRenderTargetResource::ApplyProperties(const wchar_t *name)
{
    ECBase::ECString s(name);
    if (static_cast<unsigned char>(FBEclipseResource::IsRegistered(&s)))
    {
        Multithreading::SynchSafePointer<Graphics::Texture> *shared =
            static_cast<Multithreading::SynchSafePointer<Graphics::Texture> *>(GetSharedTarget(&s));
        Graphics::TextureInternal *a = shared->Get()->GetNativeTexture();
        width = a->GetWidth();
        height = a->GetHeight();
        SetFormat(a->vf2C());
        dirty = 1;
        return true;
    }
    return false;
}

// From
// src/Rendering/0x0045ED20_Renderer_FBRenderTargetResource_SetTextureParam8.cpp
// FUNCTION: 0x0045ED20
void Renderer::FBRenderTargetResource::SetTextureParam8(float value)
{
    if (renderTarget)
    {
        ((float *)renderTarget)[2] = value;
    }
}

// From
// src/Rendering/0x0045ED40_Renderer_FBRenderTargetResource_SetTextureParamC.cpp
// FUNCTION: 0x0045ED40
void Renderer::FBRenderTargetResource::SetTextureParamC(float value)
{
    if (renderTarget != 0)
    {
        ((float *)renderTarget)[3] = value;
    }
}

// From
// src/Rendering/0x0045ED60_Renderer_FBRenderTargetResource_SetAutoClear.cpp
// FUNCTION: 0x0045ED60
void Renderer::FBRenderTargetResource::SetAutoClear(float *color)
{
    configurationFlags |= 0x80;
    (*(Color4 *)&autoClearColor) = *(Color4 *)color;
}
