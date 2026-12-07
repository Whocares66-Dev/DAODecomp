#pragma once
// Renderer::GTextureD3D9Impl: the Scaleform renderer's D3D9 texture (0x44
// bytes), a GTextureImplNode (0x1C: GTexture, then the renderer's node list at
// +8) plus the texture's own state; constructor 0x00A27B60 passes
// renderer+0x400 as the list. Slots 0-10 are GTexture's (0x00A28420 is the
// scalar deleting destructor of the one at 0x00A283B0); slot 11 is its own.
#include "GTextureImplNode.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>
namespace Graphics { class TextureInternal; }
class GRenderer;

namespace Renderer
{
class GTextureD3D9Impl : public GTextureImplNode
{
  public:
    GTextureD3D9Impl(GRenderer *renderer);                                               // 0x00A27B60
    virtual ~GTextureD3D9Impl();                                                    // 0x00A283B0
    virtual bool InitTexture(GImageBase *image, int targetWidth, int targetHeight); // 0x00A27D10
    virtual GRenderer *GetRenderer() const;                                         // 0x0086A210
    virtual bool InitTexture(int width, int height, GImage::ImageFormat format, int mipmaps, int targetWidth,
                             int targetHeight); // 0x00A28190 (the library's InitDynamicTexture)
    virtual bool InitTextureFromFile(const char *pfilename, int targetWidth,
                                     int targetHeight); // 0x00A28240
    virtual void Update(int level, int n, const UpdateRect *rects,
                        const GImageBase *pim); // 0x00A27A20
    virtual bool IsDataValid() const;           // 0x008A4B30 (shared stub)
    virtual bool InitTextureFromResource(Multithreading::SynchSafePointer<void> *textureHandle, int width,
                                         int height); // slot 11, 0x00A27CB0
    int GetFormat();                                  // 0x00A27950: the device texture's GetFormat, -1 when none
    void ReleaseTexture();                            // 0x00A27C00
    void RemoveFromRenderer();                        // 0x00A27C40

    GRenderer *renderer;                                  // +0x1C: the owning renderer (its +0x400 is the node list)
    int width;                                       // +0x20: texture size, 0 while empty
    int height;                                      // +0x24
    float uvLeft;                                    // +0x28 (0; names INFERRED from the constructor 0x00A27B60
                                                     // storing 0,0,1,1)
    float uvTop;                                     // +0x2C (0)
    float uvRight;                                   // +0x30 (1)
    float uvBottom;                                  // +0x34 (1)
    Multithreading::SynchSafePointer<void> resource; // +0x38: the texture resource the device texture came from
    Graphics::TextureInternal *d3dTexture;                                // +0x40: the device texture (null while empty)
};
} // namespace Renderer
typedef char GTextureD3D9Impl_size[sizeof(Renderer::GTextureD3D9Impl) == 0x44 ? 1 : -1];
typedef char GTextureD3D9Impl_o1c[offsetof(Renderer::GTextureD3D9Impl, renderer) == 0x1C ? 1 : -1];
typedef char GTextureD3D9Impl_o38[offsetof(Renderer::GTextureD3D9Impl, resource) == 0x38 ? 1 : -1];
typedef char GTextureD3D9Impl_o40[offsetof(Renderer::GTextureD3D9Impl, d3dTexture) == 0x40 ? 1 : -1];
