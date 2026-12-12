#pragma once
#include <d3d9.h>
#include "Graphics/Texture2D.h"
#include "D3DDriver/D3DTextureMixIn.h"
#include "D3DDriver/D3DResetable.h"

namespace D3DDriver
{
class D3DGraphicsDriver;

// 0x68 bytes (GetMemoryFootprint reports 0x68). vftable 0x00B2E91C (23 slots),
// IMemoryFootprint's at +4 0x00B2E910, D3DTextureMixIn's at +0x2C 0x00B2E904,
// D3DResetable's at +0x38 0x00B2E8EC; constructor 0x00874D60.
class D3DTexture2D : public Graphics::Texture2D, private D3DTextureMixIn, private D3DResetable
{
  public:
    D3DTexture2D(IDirect3DTexture9 *texture, int width, int height, int levels, unsigned usage, int format,
                 unsigned bytesPerPixel, int pool,
                 D3DGraphicsDriver *driver);    // 0x00874D60
    virtual ~D3DTexture2D();                    // 0x00874E60
    virtual void BindToStageIfValid(int stage); // slot 2, 0x00874A30
    virtual void BindToStage(int stage);        // slot 3, 0x008749D0
    virtual int GetWidth();                     // slot 4, width (folded 0x00424040)
    virtual int GetHeight();                    // slot 5, height (folded 0x0081F0F0)
    virtual int GetPool();                      // slot 9, pool (folded 0x00874E40)
    virtual int GetBytesPerPixel();             // slot 10, bytesPerPixel (folded 0x0052AE60)
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // slot 19, 0x008760E0
    virtual bool HasDeviceTexture();                                              // slot 20, 0x00874E50
    virtual void LockLevel(int level, const void *rect, Graphics::LockedRect *locked,
                           unsigned flags); // slot 21, 0x00876250
    virtual void UnlockLevel(int level);    // slot 22, 0x00876450
    virtual void GetMemoryFootprint(int *size,
                                    int *bytes);          // IMemoryFootprint slot 1, 0x00874F00
    virtual IDirect3DBaseTexture9 *GetBaseTexture();      // D3DTextureMixIn slot 0, deviceTexture (folded 0x009601A0)
    virtual void ReleaseForReset(IDirect3DDevice9 *device); // D3DResetable slot 1, 0x00874B30
    virtual void OnDeviceReset(IDirect3DDevice9 *device); // D3DResetable slot 2 (folded no-op 0x00455850)
    virtual void OnDeviceLost(IDirect3DDevice9 *device);  // D3DResetable slot 3, 0x00874B10

    void CreateDeviceTexture(IDirect3DDevice9 *device, int width,
                             int height); // 0x00874B40

    int width;                        // +0x44
    int height;                       // +0x48
    IDirect3DTexture9 *deviceTexture; // +0x4C
    unsigned usage;                   // +0x50
    unsigned format;                  // +0x54, the D3DFORMAT (hides TextureInternal::format)
    int bytesPerPixel;                // +0x58
    int pool;                         // +0x5C, 0 D3DPOOL_DEFAULT, 1 D3DPOOL_MANAGED
    int unk60;                        // +0x60, 0 from the constructor
    bool unk64;                       // +0x64, false from the constructor
};
} // namespace D3DDriver
