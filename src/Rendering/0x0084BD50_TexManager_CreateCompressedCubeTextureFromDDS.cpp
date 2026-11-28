#include <string.h>
#include <windows.h>
#include <ddraw.h>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/LockedRect.h"

#include "TexManager.h"

namespace TexManager
{
static __forceinline unsigned int CompressedSize(unsigned int width, const volatile unsigned int &storedHeight,
                                                 const DDSFormat *fmt)
{
    unsigned int blockSize = fmt->blockDim;
    unsigned int paddedWidth = blockSize;
    if (blockSize <= width)
        paddedWidth = width;
    unsigned int paddedHeight = storedHeight;
    if (blockSize > paddedHeight)
        paddedHeight = blockSize;
    return (((paddedWidth / blockSize) * paddedHeight) / blockSize) * fmt->dstBpp;
}

static __forceinline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}

// FUNCTION: 0x0084BD50
Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                             Graphics::GraphicsDriver *device, const DDSFormat *fmt,
                                                             int keepSmallMips)
{
    unsigned int levels = 1;
    unsigned int initialHeight = header->height;
    unsigned int height = initialHeight;
    unsigned int width = header->width;
    if (width <= (unsigned int)device->vfunction42()->unk04 &&
        initialHeight <= (unsigned int)device->vfunction42()->unk08)
    {
        if (header->flags & 0x20000)
            levels = header->mipCount;
        if (!keepSmallMips)
        {
            while ((width >> (levels - 1)) < 4 || (initialHeight >> (levels - 1)) < 4)
                --levels;
        }

        unsigned int initialCount = CompressedSize(width, height, fmt);
        Graphics::TextureCubeMap *texture =
            device->CreateTextureCubeMap(header->width, levels, 0, fmt->format, keepSmallMips);
        if (texture)
        {
            const char *source = reinterpret_cast<const char *>(header) + sizeof(DWORD) + sizeof(DDSURFACEDESC2);
            for (unsigned int face = 0; face < 6; ++face)
            {
                unsigned int count = initialCount;
                unsigned int mipWidth = header->width;
                height = header->height;
                for (unsigned int level = 0; level < levels; ++level)
                {
                    RECT region;
                    region.bottom = height;
                    region.top = 0;
                    region.left = 0;
                    region.right = mipWidth;
                    Graphics::LockedRect locked;
                    texture->LockFace(face, level, (unsigned int)&region, (unsigned int)&locked, 0);
                    memcpy(locked.bits, source, count);
                    texture->UnlockFace(face, level);
                    unsigned int halfWidth = mipWidth >> 1;
                    if ((int)halfWidth > 0)
                        mipWidth = halfWidth;
                    else
                        mipWidth = 1;
                    unsigned int halfHeight = height >> 1;
                    if ((int)halfHeight > 0)
                        height = halfHeight;
                    else
                        height = 1;
                    source += count;
                    count = ((MaxU(fmt->blockDim, mipWidth) / fmt->blockDim) * MaxU(fmt->blockDim, height) /
                             fmt->blockDim) *
                            fmt->dstBpp;
                }
            }
            return texture;
        }
    }
    return 0;
}
} // namespace TexManager
