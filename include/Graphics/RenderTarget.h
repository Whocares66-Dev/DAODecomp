#pragma once
#include "General/Token.h"
#include "Graphics/IMemoryFootprint.h"

namespace ECFileAccess
{
class ImageTextInfo;
}

namespace Graphics
{
class IViewport;

class RenderTarget : public General::Token, public IMemoryFootprint
{
  public:
    virtual ~RenderTarget();
    virtual int GetWidth();  // 0x0096BDF0
    virtual int GetHeight(); // 0x0086A210
    virtual void BindAsRenderTarget(int index, bool colour, bool depth) = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile(const wchar_t *path, int format, int x, int y, int w, int h,
                            ECFileAccess::ImageTextInfo *info) = 0;
    virtual void vf18() = 0;

    RenderTarget() : viewport(0), flags(0), width(0), height(0)
    {
    }
    float widthScale;    // +0x08 (-1.0f from the D3D constructor)
    float heightScale;   // +0x0C (-1.0f)
    IViewport *viewport; // +0x10
    unsigned int flags;  // +0x14
    int width;           // +0x18
    int height;          // +0x1C
};
} // namespace Graphics
