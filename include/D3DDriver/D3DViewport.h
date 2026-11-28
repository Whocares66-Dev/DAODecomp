#pragma once
#include "General/Token.h"

namespace Graphics
{
class IViewport : public General::Token
{
  public:
    virtual ~IViewport() = 0;
};
} // namespace Graphics

union ViewportDepth {
    float f;
    int i;
    __forceinline void operator=(float v)
    {
        f = v;
    }
    __forceinline void operator=(int v)
    {
        i = v;
    }
};
namespace D3DDriver
{
class D3DViewport : public Graphics::IViewport
{
  public:
    virtual ~D3DViewport()
    {
    } // slot 0, 0x0086FEB0
    virtual void Set(int x, int y, int width, int height, float minZ,
                     float maxZ); // new slot 1, matched, 0x0086FE50
    virtual void Apply();         // new slot 2, matched, 0x0086FE10
    virtual void vf0C();          /* new slot 3, not yet matched */
    virtual void vf10();          /* new slot 4, not yet matched */
    virtual int Get();            // new slot 5, matched, 0x0053CC40 (width, BeginDisplay 0x00A20F10 [vftable+0x14])
    virtual int vf18(); /* new slot 6: height; BeginDisplay 0x00A20F10 calls it [vftable+0x18] and tests the int result
                         */
    virtual float GetY();
    virtual float GetMax(); // new slot 8, matched, 0x0050F1E0
    D3DViewport();
    int unk4;  // +0x4 own, 3 files
    int unk8;  // +0x8 own, 3 files
    int unkC;  // +0xC own, 3 files
    int unk10; // +0x10 own, 3 files
    ViewportDepth unk14;
    ViewportDepth unk18;
};
} // namespace D3DDriver
