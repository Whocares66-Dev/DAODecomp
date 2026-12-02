#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"
namespace Multithreading
{
class Mutex;
}

namespace Graphics
{
class MemoryFootprintTally;
class Texture2D;

// The engine's texture base: 0x24 bytes. vftable 0x00AF8A8C (21 slots), the
// IMemoryFootprint table at +4 0x00AF8A7C. Read from the exe (2026-11-24): the
// constructor 0x005545F0, the destructor 0x00554640, and the slots of this
// table against the tables of TextureCubeMap 0x00AF8AF4, TextureVolume
// 0x00AF8B64, Texture2D 0x00AF8BD4 and the three D3D textures. Several base
// slots are linker-folded stubs (return -1, return a field, return false).
class TextureInternal : public General::Token, public IMemoryFootprint
{
  public:
    TextureInternal();                                         // 0x005545F0
    virtual ~TextureInternal();                                // slot 0, 0x00554640
    virtual int GetKind();                                     // slot 1, kind (+0xC); folded 0x0053CC40
    virtual void BindToStageIfValid(int stage) = 0;            // slot 2
    virtual void BindToStage(int stage) = 0;                   // slot 3
    virtual int GetWidth();                                    // slot 4, -1 here; 2-D and volume textures
    virtual int GetHeight() { return -1; }                                   // slot 5, -1 here; 2-D and volume textures
    virtual int GetDepth() { return -1; }                                    // slot 6, -1 here; volume textures
    virtual int GetEdgeLength() { return -1; }                               // slot 7, -1 here; cube maps
    virtual int GetFormat() { return format; }                                   // slot 8, format (+0x10)
    virtual int GetPool() { return -1; }                                     // slot 9, -1 here; 2-D textures and cube maps
    virtual int GetBytesPerPixel() = 0;                        // slot 10
    virtual int vf2C();                                        // slot 11, returns format (+0x10) as slot 8 does
    virtual bool WriteLevel(void *src, int level, int unused); // slot 12
    virtual bool ReadRect(int *rect, void *buffer, int level,
                          int unused); // slot 13
    virtual bool WriteRect(int *rect, void *buffer, int level,
                           int unused); // slot 14
    virtual bool CopyRectFrom(Texture2D *source, int *sourceRect, int *destinationRect, int level,
                              int unused); // slot 15, 0x00554500
    virtual bool LockTopLevel(int *width, int *height, int *pitch,
                              void **bits);                                 // slot 16
    virtual bool UnlockTopLevel();                                          // slot 17
    virtual void *GetNativeTexture() { return nativeTexture; }                                       // slot 18, nativeTexture (+0x14)
    virtual void CollectResourceFootprint(MemoryFootprintTally *tally) = 0; // slot 19
    virtual bool HasDeviceTexture() = 0;                                    // slot 20

    void RegisterTextureMemory(); // 0x00554440
    void LockMutex();             // 0x00554470
    void UnlockMutex();           // 0x005544F0
    void SetFormat(int value);   // a folded setter of +0x10 (Stub::SetDword_0x10)
    unsigned int GetLevels();     // 0x007B51E0 (folded Stub::GetDword_0x8)

    unsigned levels;              // +0x08
    int kind;                     // +0x0C, 1 Texture2D, 2 TextureCubeMap, 3 TextureVolume
    int format;                   // +0x10, the engine's format index
    void *nativeTexture;          // +0x14
    int registeredMemory;         // +0x18
    bool flag1C;                  // +0x1C
    Multithreading::Mutex *mutex; // +0x20
    static int s_totalTextureBytes;
};
} // namespace Graphics
