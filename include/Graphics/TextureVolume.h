#pragma once
#include <d3d9.h>
#include "Graphics/TextureInternal.h"

namespace Graphics
{
struct LockedBox : D3DLOCKED_BOX
{
    LockedBox(); // 0x0041CAF0 (folded Stub::ZeroDwords_0_4_8)
};

// 0x24 bytes. vftable 0x00AF8B64 (23 slots), the IMemoryFootprint table at +4
// 0x00AF8B54; constructor 0x00554740.
class TextureVolume : public TextureInternal
{
  public:
    TextureVolume();             // 0x00554740
    virtual ~TextureVolume();    // 0x00554770
    virtual int GetWidth() = 0;  // slot 4
    virtual int GetHeight() = 0; // slot 5
    virtual int GetDepth() = 0;  // slot 6
    virtual void Lock(int level, const D3DBOX *box, LockedBox *lockedBox,
                      unsigned flags) = 0; // slot 21
    virtual void Unlock(int level) = 0;    // slot 22
};
} // namespace Graphics
