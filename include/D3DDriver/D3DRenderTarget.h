#pragma once
// D3DDriver::D3DRenderTarget: a Direct3D 9 render target (a back buffer, or a surface of a texture / cube face) with
// its depth surface. Size 0x58 (structs.csv, `push 0x58` at 0x00869678). Bases: Graphics::RenderTarget at +0 (Token
// vptr +0, IMemoryFootprint vptr +4, 0x20 bytes) and D3DResetable at +0x20 (0xC bytes).
// Constructors 0x008766C0 (a back buffer: the driver's viewport is created and sized) and 0x00876880 (a texture or
// cube-face target), destructor 0x00876A50 (scalar deleting 0x00876F10).
#include <d3d9.h>
#include "Graphics/RenderTarget.h"
#include "D3DDriver/D3DResetable.h"

namespace Graphics {
class TextureInternal;
}

namespace D3DDriver {
class D3DGraphicsDriver;
class D3DTexture2D;

class D3DRenderTarget : public Graphics::RenderTarget, private D3DResetable {
public:
    D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                    D3DGraphicsDriver* drv, bool isBack, int index);                      // 0x008766C0
    D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                    D3DGraphicsDriver* drv, int mipLevel, D3DTexture2D* tex, unsigned char flag);  // 0x00876880
    virtual ~D3DRenderTarget();                                                           // 0x00876A50

    virtual void BindAsRenderTarget(int index, bool colour, bool depth);                  // slot 3, 0x00876DE0
    virtual void MarkUnbound();                                                           // slot 4, 0x00876E80
    virtual void SaveToFile();                                                            // slot 5
    virtual void vf18();                                                                  // slot 6
    virtual IDirect3DSurface9* vf1C() { return colorSurface; }                            // slot 7 (0x00875210)
    virtual IDirect3DSurface9* vf20() { return depthSurface; }                            // slot 8 (0x00424040)
    virtual void GetMemoryFootprint(int* a, int* b);                                      // IMemoryFootprint, 0x00876E90
    virtual void OnDeviceReset(IDirect3DDevice9* device);                                 // D3DResetable, 0x00876F30
    virtual void OnDeviceLost(int unused);                                                // D3DResetable, 0x00876B00

    void CreateCubeFaceTarget(IDirect3DDevice9* device);                                  // 0x00876D40
    void CreateTexture2DTarget(IDirect3DDevice9* dev);                                    // 0x00876B50

    int level;                          // +0x2C
    D3DFORMAT depthFormat;              // +0x30 (D3DSURFACE_DESC.Format of the depth surface)
    int face;                           // +0x34
    Graphics::TextureInternal* texture; // +0x38 (2-D texture or cube map)
    unsigned char field_0x3C;           // +0x3C
    bool isBackBuffer;                  // +0x3D
    char pad_003E[2];                   // +0x3E
    IDirect3DSurface9* colorSurface;    // +0x40
    IDirect3DSurface9* depthSurface;    // +0x44
    int backBufferIndex;                // +0x48
    int unk4C;                          // +0x4C
    unsigned char field_0x50;           // +0x50
    bool depthSurfaceNotOwned;          // +0x51
    char pad_0052[2];                   // +0x52
    int unk54;                          // +0x54
};
}
