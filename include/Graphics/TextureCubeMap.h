#pragma once
#include "Graphics/TextureInternal.h"

struct tagRECT;
namespace Graphics
{
class LockedRect;
// 0x24 bytes. vftable 0x00AF8AF4 (23 slots), the IMemoryFootprint table at +4
// 0x00AF8AE4; constructor 0x005546F0.
class TextureCubeMap : public TextureInternal
{
  public:
    TextureCubeMap();                // 0x005546F0
    virtual ~TextureCubeMap();       // 0x00554720
    virtual int GetEdgeLength() = 0; // slot 7
    virtual int GetPool() = 0;       // slot 9
    virtual void LockFace(unsigned face, unsigned level, const tagRECT *rect, LockedRect *locked, unsigned flags) = 0; // slot 21
    virtual void UnlockFace(int face, unsigned level) = 0;                                                    // slot 22
};
} // namespace Graphics
