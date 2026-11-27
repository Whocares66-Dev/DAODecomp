#include "Renderer/GTextureD3D9Impl.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics {
void* __cdecl GetSubmitDriver();
}



// FUNCTION: 0x00A27C00
void Renderer::GTextureD3D9Impl::ReleaseTexture()
{
    if (d3dTexture != 0) {
        if (resource.target != 0) {
            resource = (void*)0;
            d3dTexture = 0;
            return;
        }
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, void*))vt[0xc4 / 4])(drv, d3dTexture);
        d3dTexture = 0;
    }
}
