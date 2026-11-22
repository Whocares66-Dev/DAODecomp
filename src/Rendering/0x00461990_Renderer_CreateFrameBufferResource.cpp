#define wstring VectorResourceString
#include "Renderer/FBVector4fResource.h"
#undef wstring
#include <windows.h>

// Each resource header describes the base class as seen by its own implementation.
#define FrameBufferResource Float32ResourceBase
#include "Renderer/FBFloat32Resource.h"
#undef FrameBufferResource

#define FrameBufferResource BackbufferResourceBase
#include "Renderer/FBBackbufferResource.h"
#undef FrameBufferResource

#define FrameBufferResource EclipseResourceBase
#include "Renderer/FBEclipseResource.h"
#undef FrameBufferResource

#define FrameBufferResource TextureResourceBase
#define wstring TextureResourceString
#include "Renderer/FBTextureResource.h"
#undef wstring
#undef FrameBufferResource
#undef handle
#undef unk34
#undef texHandle

#define FrameBufferResource RenderTargetResourceBase
#define SynchSafePointer RenderTargetSynchSafePointer
#define FBEclipseResource EclipseRegistration
#include "Renderer/FBRenderTargetResource.h"
#undef FBEclipseResource
#undef SynchSafePointer
#undef FrameBufferResource

namespace Renderer {
void* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
}

// FUNCTION: 0x00461990
void* __cdecl Renderer::CreateFrameBufferResource(const wchar_t* name, int kind)
{
    void* pvVar2 = 0;
    if (name != 0) {
        std::wstring s(name);
        switch (kind) {
        case 0: {
            FBRenderTargetResource* r = new FBRenderTargetResource(s);
            pvVar2 = r;
            break;
        }
        case 2: {
            FBTextureResource* r = new FBTextureResource(reinterpret_cast<const std::TextureResourceString&>(s));
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource* r = new FBFloat32Resource(&s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource* r = new FBVector4fResource(reinterpret_cast<const std::VectorResourceString&>(s));
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource* r = new FBEclipseResource(&s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource* r = new FBBackbufferResource(&s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}
