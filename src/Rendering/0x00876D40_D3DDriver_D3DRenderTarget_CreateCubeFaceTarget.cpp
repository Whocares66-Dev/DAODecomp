#include "D3DDriver/D3DTextureCubeMap.h"  // verified class header (tools/adopt.py)
class IDirect3DSurface9;



namespace D3DDriver {

class D3DRenderTarget {
public:
    int pad0[5];
    unsigned int flags;         // +0x14
    int pad1[5];
    int level;                  // +0x2C
    unsigned int depthFormat;   // +0x30
    int face;                   // +0x34
    D3DTextureCubeMap* texture; // +0x38
    int pad2;
    IDirect3DSurface9* colorSurface;  // +0x40
    IDirect3DSurface9* depthSurface;  // +0x44
    void CreateCubeFaceTarget(IDirect3DDevice9* device);
};

}

// FUNCTION: 0x00876D40
void D3DDriver::D3DRenderTarget::CreateCubeFaceTarget(IDirect3DDevice9* device)
{
    // The verified header leaves this slot's return type unresolved.
    typedef int (__thiscall *GetDimensionFn)(D3DTextureCubeMap*);
    int w = ((GetDimensionFn)(*(void***)texture)[7])(texture);
    int h = ((GetDimensionFn)(*(void***)texture)[7])(texture);
    unsigned int t = flags >> 1;
    bool a = (t & 1) != 0;
    bool b = (flags & 1) != 0;
    if (a || b) {
        device->CreateDepthStencilSurface(w, h, (D3DFORMAT)depthFormat, D3DMULTISAMPLE_NONE, 0, 1, &depthSurface, 0);
    }
    texture->CreateDeviceTexture(device, w, h);
    // Dispatch through the mix-in subobject at +0x24, whose base is private.
    IDirect3DCubeTexture9* cube = (IDirect3DCubeTexture9*)
        ((D3DTextureMixIn*)((char*)texture + 0x24))->GetTechnique();
    IDirect3DSurface9* s = 0;
    // The shared COM declaration contains only the IUnknown slots.
    typedef long (__stdcall *GetCubeMapSurfaceFn)(IDirect3DCubeTexture9*, int, unsigned, IDirect3DSurface9**);
    ((GetCubeMapSurfaceFn)(*(void***)cube)[18])(cube, face, level, &s);
    colorSurface = s;
}
