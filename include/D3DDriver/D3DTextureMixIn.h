#pragma once
#include <d3d9.h>

namespace D3DDriver
{
class D3DGraphicsDriver;
class D3DStateCache;

// The D3D side of the three device textures: 12 bytes, vftable 0x00B2E84C (2
// slots, both pure: the destructor is declared pure and still has a body,
// 0x008749C0, which the textures' constructors reach on unwind). At +0x2C in
// D3DTexture2D, +0x24 in D3DTextureCubeMap and D3DTextureVolume.
class D3DTextureMixIn
{
  public:
    // stateCache is the driver's D3DStateCache member at +0x1AC
    // (D3DGraphicsDriver has no header yet)
    D3DTextureMixIn(D3DGraphicsDriver *d)
        : driver(d), stateCache(reinterpret_cast<D3DStateCache *>(reinterpret_cast<char *>(d) + 0x1ac))
    {
    }
    virtual IDirect3DBaseTexture9 *GetBaseTexture() = 0; // slot 0: the device texture
    virtual ~D3DTextureMixIn() = 0;                      // slot 1, 0x008749C0
    D3DGraphicsDriver *driver;                           // +0x4
    D3DStateCache *stateCache;                           // +0x8
};
} // namespace D3DDriver
