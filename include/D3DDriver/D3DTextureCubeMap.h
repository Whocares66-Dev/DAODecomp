#pragma once
#include <d3d9.h>
#include "Graphics/TextureCubeMap.h"
#include "D3DDriver/D3DTextureMixIn.h"
#include "D3DDriver/D3DResetable.h"

namespace D3DDriver
{
class D3DGraphicsDriver;

// 0x54 bytes (GetMemoryFootprint reports 0x54). vftable 0x00B2E88C (23 slots),
// IMemoryFootprint's at +4 0x00B2E87C, D3DTextureMixIn's at +0x24 0x00B2E870,
// D3DResetable's at +0x30 0x00B2E858; constructor 0x00874BD0.
class D3DTextureCubeMap : public Graphics::TextureCubeMap, private D3DTextureMixIn, private D3DResetable
{
  public:
    D3DTextureCubeMap(IDirect3DCubeTexture9 *texture, unsigned edge, unsigned levels, unsigned usage, unsigned format,
                      int bytesPerPixel, int pool,
                      D3DGraphicsDriver *driver); // 0x00874BD0
    virtual ~D3DTextureCubeMap();                 // 0x00874CA0
    virtual void BindToStageIfValid(int stage);   // slot 2, 0x00874A60 (the same code as the volume's)
    virtual void BindToStage(int stage);          // slot 3, 0x00874A00 (the same code as the volume's)
    virtual int GetEdgeLength();                  // slot 7, edgeLength (folded 0x004F6A90)
    virtual int GetPool();                        // slot 9, pool (folded 0x00875220)
    virtual int GetBytesPerPixel();               // slot 10, bytesPerPixel (folded 0x00424060)
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // slot 19, 0x00876120
    virtual bool HasDeviceTexture();                                              // slot 20 (folded 0x008A4B30)
    virtual void LockFace(unsigned face, unsigned level, const tagRECT *rect, Graphics::LockedRect *locked,
                          unsigned flags);             // slot 21, 0x00876350
    virtual void UnlockFace(int face, unsigned level); // slot 22, 0x00876530
    virtual void GetMemoryFootprint(int *size,
                                    int *bytes);          // IMemoryFootprint slot 1, 0x00874FE0
    virtual IDirect3DBaseTexture9 *GetBaseTexture();      // D3DTextureMixIn slot 0, deviceTexture (folded 0x0086A210)
    virtual void ReleaseForReset(IDirect3DDevice9 *device); // D3DResetable slot 1 (folded no-op 0x00455850;
                                                            // the base's calls OnDeviceLost)
    virtual void OnDeviceReset(IDirect3DDevice9 *device); // D3DResetable slot 2 (folded no-op 0x00455850)
    virtual void OnDeviceLost(IDirect3DDevice9 *device);  // D3DResetable slot 3, 0x00874D40

    void CreateDeviceTexture(IDirect3DDevice9 *device, int width,
                             int height); // 0x00874B90

    unsigned edgeLength;                  // +0x3C
    IDirect3DCubeTexture9 *deviceTexture; // +0x40
    unsigned usage;                       // +0x44
    unsigned format;                      // +0x48, the D3DFORMAT (hides TextureInternal::format)
    int bytesPerPixel;                    // +0x4C
    int pool;                             // +0x50
};
} // namespace D3DDriver
