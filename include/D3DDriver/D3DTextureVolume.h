#pragma once
#include <d3d9.h>
#include "Graphics/TextureVolume.h"
#include "D3DDriver/D3DTextureMixIn.h"
#include "D3DDriver/D3DResetable.h"

namespace D3DDriver
{
class D3DGraphicsDriver;

// 0x54 bytes (GetMemoryFootprint reports 0x54). vftable 0x00B2E9AC (23 slots),
// IMemoryFootprint's at +4 0x00B2E9A0, D3DTextureMixIn's at +0x24 0x00B2E994,
// D3DResetable's at +0x30 0x00B2E97C; constructor 0x00875140.
class D3DTextureVolume : public Graphics::TextureVolume, private D3DTextureMixIn, private D3DResetable
{
  public:
    D3DTextureVolume(IDirect3DVolumeTexture9 *texture, unsigned width, unsigned height, unsigned depth, unsigned levels,
                     D3DFORMAT format, unsigned bytesPerPixel,
                     D3DGraphicsDriver *driver); // 0x00875140
    virtual ~D3DTextureVolume();                 // 0x00875240
    virtual void BindToStageIfValid(int stage);  // slot 2 (folded with the cube map's, 0x00874A60)
    virtual void BindToStage(int stage);         // slot 3 (folded with the cube map's, 0x00874A00)
    virtual int GetWidth();                      // slot 4, width (folded 0x004F6A90)
    virtual int GetHeight()
    {
        return height;
    }                               // slot 5, height (folded 0x00875210)
    virtual int GetDepth();         // slot 6, depth (folded 0x00424040)
    virtual int GetBytesPerPixel(); // slot 10, bytesPerPixel (folded 0x00875220)
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // slot 19, 0x00876160
    virtual bool HasDeviceTexture();                                              // slot 20, 0x00875230
    virtual void Lock(int level, const D3DBOX *box, Graphics::LockedBox *lockedBox,
                      unsigned flags); // slot 21, 0x00874A90
    virtual void Unlock(int level);    // slot 22, 0x00874AF0
    virtual void GetMemoryFootprint(int *size,
                                    int *bytes);          // IMemoryFootprint slot 1, 0x008750A0
    virtual IDirect3DBaseTexture9 *GetBaseTexture();      // D3DTextureMixIn slot 0, d3dTexture (folded 0x004F6A80)
    virtual void ReleaseForReset(IDirect3DDevice9 *device); // D3DResetable slot 1 (folded no-op 0x00455850;
                                                            // the base's calls OnDeviceLost)
    virtual void OnDeviceReset(IDirect3DDevice9 *device); // D3DResetable slot 2 (folded no-op 0x00455850)
    virtual void OnDeviceLost(IDirect3DDevice9 *device);  // D3DResetable slot 3, 0x008752E0

    int width;                           // +0x3C
    int height;                          // +0x40
    int depth;                           // +0x44
    IDirect3DVolumeTexture9 *d3dTexture; // +0x48
    D3DFORMAT format;                    // +0x4C, hides TextureInternal::format
    int bytesPerPixel;                   // +0x50
};
} // namespace D3DDriver
