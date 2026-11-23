#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#define SynchSafePointer RenderTargetSynchSafePointer
#include "Renderer/FBRenderTargetResource.h"
#undef SynchSafePointer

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
            FBTextureResource* r = new FBTextureResource(s);
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource* r = new FBFloat32Resource(s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource* r = new FBVector4fResource(s);
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource* r = new FBEclipseResource(s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource* r = new FBBackbufferResource(s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}
