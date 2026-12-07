#pragma once
#include "General/Token.h"

namespace Graphics
{
class IViewport : public General::Token
{
  public:
    virtual ~IViewport() = 0;
    // slot 1 (D3DViewport 0x0086FE50; FBRenderTargetResource::AdoptShared
    // 0x00461B30 calls it through the render target's viewport)
    virtual void Set(int x, int y, int width, int height, float minZ, float maxZ) = 0;
    virtual void Apply() = 0;
    virtual int GetLeft() = 0;
    virtual int GetTop() = 0;
    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;
    virtual float GetY() = 0;
    virtual float GetMax() = 0;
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
    // The destructor is the implicit one (slot 0, 0x0086FEB0)
    virtual void Set(int x, int y, int width, int height, float minZ,
                     float maxZ); // new slot 1, matched, 0x0086FE50
    virtual void Apply();         // slot 2, matched, 0x0086FE10
    virtual int GetLeft();        // slot 3, folded getter at 0x00A222A0
    virtual int GetTop();         // slot 4, folded getter at 0x007B51E0
    virtual int GetWidth();       // slot 5, folded getter at 0x0053CC40
    virtual int GetHeight()
    {
        return height;
    } // slot 6, folded getter at 0x0041F050
    virtual float GetY();
    virtual float GetMax(); // slot 8, matched, 0x0050F1E0
    D3DViewport();
    int left;   // +0x04
    int top;    // +0x08
    int width;  // +0x0C
    int height; // +0x10
    ViewportDepth minDepth;
    ViewportDepth maxDepth;
};
} // namespace D3DDriver
