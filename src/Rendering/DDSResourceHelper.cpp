// The original translation unit of the object 0x0084AE70..0x0084C010 (tools/tu_map.py), functions in exe order.

#include "PCH/GraphicsPCH.h"
#include "TexManager/DDS.h"
#include "TexManager/DDSResourceHelper.h"
#include "TexManager/TextureManager.h"
#include "TexManager/TexturePool.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/Texture.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include <d3d9.h>
#include <string.h>
#include <windows.h>

namespace TexManager
{
namespace DDS
{
// DDS header, flag, and FourCC constants emitted before s_formatInfo (GOG .rdata 0x00B2B354..0x00B2B3DF, 140 B).
extern const unsigned int kDdsMagic = 0x20534444u;
extern const unsigned int kDdsHeaderSize = 0x0000007Cu;
extern const unsigned int kDdsPixelFormatSize = 0x00000020u;
extern const unsigned int kDdsdCaps = 0x00000001u;
extern const unsigned int kDdsdHeight = 0x00000002u;
extern const unsigned int kDdsdWidth = 0x00000004u;
extern const unsigned int kDdsdPitch = 0x00000008u;
extern const unsigned int kDdsdPixelFormat = 0x00001000u;
extern const unsigned int kDdsdMipMapCount = 0x00020000u;
extern const unsigned int kDdsdLinearSize = 0x00080000u;
extern const unsigned int kDdsdDepth = 0x00800000u;
extern const unsigned int kDdpfAlphaPixels = 0x00000001u;
extern const unsigned int kDdpfFourCC = 0x00000004u;
extern const unsigned int kDdpfIndexed = 0x00000020u;
extern const unsigned int kDdpfRgb = 0x00000040u;
extern const unsigned int kDdsCapsComplex = 0x00000008u;
extern const unsigned int kDdsCapsTexture = 0x00001000u;
extern const unsigned int kDdsCapsMipMap = 0x00400000u;
extern const unsigned int kDdsCaps2CubeMap = 0x00000200u;
extern const unsigned int kDdsCaps2CubeMapPositiveX = 0x00000400u;
extern const unsigned int kDdsCaps2CubeMapNegativeX = 0x00000800u;
extern const unsigned int kDdsCaps2CubeMapPositiveY = 0x00001000u;
extern const unsigned int kDdsCaps2CubeMapNegativeY = 0x00002000u;
extern const unsigned int kDdsCaps2CubeMapPositiveZ = 0x00004000u;
extern const unsigned int kDdsCaps2CubeMapNegativeZ = 0x00008000u;
extern const unsigned int kDdsCaps2Volume = 0x00200000u;
extern const unsigned int kFourCCDXT1 = 0x31545844u;
extern const unsigned int kFourCCDXT2 = 0x32545844u;
extern const unsigned int kFourCCDXT3 = 0x33545844u;
extern const unsigned int kFourCCDXT4 = 0x34545844u;
extern const unsigned int kFourCCDXT5 = 0x35545844u;
extern const unsigned int kFourCCATI2 = 0x32495441u;
extern const unsigned int kFourCCA16B16G16R16FXenon = 0x1A200071u;
extern const unsigned int kFourCCA16B16G16R16FExpandXenon = 0x1A20007Cu;
extern const unsigned int kFourCCA16B16G16R16F = 0x00000071u;
} // namespace DDS

static inline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}
} // namespace TexManager

TexManager::DDSResourceHelper *CreateDDSResourceHelper()
{
    return new TexManager::DDSResourceHelper();
}

// FUNCTION: 0x0084AE70
bool __cdecl TexManager::DDS::IsDXT1(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfFourCC) != 0 && ddspf->fourCC == kFourCCDXT1)
        return true;
    return false;
}

// FUNCTION: 0x0084AE90
bool __cdecl TexManager::DDS::IsDXT3(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfFourCC) != 0 && ddspf->fourCC == kFourCCDXT3)
        return true;
    return false;
}

// FUNCTION: 0x0084AEB0
bool __cdecl TexManager::DDS::IsDXT5(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfFourCC) != 0 && ddspf->fourCC == kFourCCDXT5)
        return true;
    return false;
}

// FUNCTION: 0x0084AED0
bool __cdecl TexManager::DDS::IsATI2(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfFourCC) != 0 && ddspf->fourCC == kFourCCATI2)
        return true;
    return false;
}

// FUNCTION: 0x0084AEF0
bool __cdecl TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
    if (formatId == DDSFormat::DXT1 || formatId == DDSFormat::DXT3 || formatId == DDSFormat::DXT5 ||
        formatId == DDSFormat::ATI2)
        return true;
    return false;
}

// FUNCTION: 0x0084AF10
bool __cdecl TexManager::DDS::IsA8R8G8B8(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfRgb) != 0 && (ddspf->flags & kDdpfAlphaPixels) != 0 && ddspf->rgbBitCount == 0x20 &&
        ddspf->rMask == 0xff0000 && ddspf->gMask == 0xff00 && ddspf->bMask == 0xff && ddspf->aMask == 0xff000000)
        return true;
    return false;
}

// FUNCTION: 0x0084AF60
bool __cdecl TexManager::DDS::IsR8G8B8(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfRgb) != 0 && (ddspf->flags & kDdpfAlphaPixels) == 0 && ddspf->rgbBitCount == 0x18 &&
        ddspf->rMask == 0xff0000 && ddspf->gMask == 0xff00 && ddspf->bMask == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFA0
bool __cdecl TexManager::DDS::IsX8R8G8B8(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfRgb) != 0 && (ddspf->flags & kDdpfAlphaPixels) == 0 && ddspf->rgbBitCount == 0x20 &&
        ddspf->rMask == 0xff0000 && ddspf->gMask == 0xff00 && ddspf->bMask == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFE0
bool __cdecl TexManager::DDS::IsA4R4G4B4(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfRgb) != 0 && (ddspf->flags & kDdpfAlphaPixels) != 0 && ddspf->rgbBitCount == 0x10 &&
        ddspf->rMask == 0xf00 && ddspf->gMask == 0xf0 && ddspf->bMask == 0xf && ddspf->aMask == 0xf000)
        return true;
    return false;
}

// FUNCTION: 0x0084B020
bool __cdecl TexManager::DDS::IsFloatFourCC(const DDSPixelFormat *ddspf)
{
    if ((ddspf->flags & kDdpfFourCC) != 0 && (ddspf->fourCC & kFourCCA16B16G16R16F) != 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B040
bool __cdecl TexManager::DDS::IsL8(const DDSPixelFormat *ddspf)
{
    if (ddspf->rgbBitCount == 8 && ddspf->rMask == 0xff && ddspf->gMask == 0 && ddspf->bMask == 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B070
bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int *caps)
{
    if ((caps[0] & kDdsCapsComplex) != 0)
    {
        unsigned int faceFlags = caps[1];
        if ((faceFlags & kDdsCaps2CubeMap) != 0 && (faceFlags & kDdsCaps2CubeMapPositiveX) != 0 &&
            (faceFlags & kDdsCaps2CubeMapNegativeX) != 0 && (faceFlags & kDdsCaps2CubeMapPositiveY) != 0 &&
            (faceFlags & kDdsCaps2CubeMapNegativeY) != 0 && (faceFlags & kDdsCaps2CubeMapPositiveZ) != 0 &&
            (faceFlags & kDdsCaps2CubeMapNegativeZ) != 0)
            return true;
    }
    return false;
}

// FUNCTION: 0x0084B0C0
bool __cdecl TexManager::DDS::IsVolume(const DDSFileHeader *ddsHeader)
{
    if ((ddsHeader->caps[1] & kDdsCaps2Volume) != 0 && ddsHeader->depth > 0)
    {
        if (ddsHeader->depth == 1)
            return false;
        return true;
    }
    return false;
}

namespace TexManager
{
// FUNCTION: 0x0084B0E0
const DDSFormat *__cdecl DDS::GetFormatInfo(const DDSPixelFormat *pixelFormat)
{
    static const DDSFormat s_formatInfo[] = {
        {DDSFormat::DXT1, 0x16, 4, 8, 8},          {DDSFormat::DXT3, 0x18, 4, 16, 16},
        {DDSFormat::DXT5, 0x1A, 4, 16, 16},        {DDSFormat::ATI2, 0x28, 4, 16, 16},
        {DDSFormat::A8R8G8B8, 3, 1, 4, 4},         {DDSFormat::R8G8B8, 4, 1, 3, 4},
        {DDSFormat::X8R8G8B8, 4, 1, 4, 4},         {DDSFormat::A4R4G4B4, 0x25, 1, 2, 2},
        {DDSFormat::A16B16G16R16F, 0x21, 1, 8, 8}, {DDSFormat::L8, 0xC, 1, 1, 1},
    };
    if (IsDXT1(pixelFormat))
    {
        return s_formatInfo;
    }
    if (IsDXT3(pixelFormat))
    {
        return s_formatInfo + 1;
    }
    if (IsDXT5(pixelFormat))
    {
        return s_formatInfo + 2;
    }
    if (IsATI2(pixelFormat))
    {
        return s_formatInfo + 3;
    }
    if (IsA8R8G8B8(pixelFormat))
    {
        return s_formatInfo + 4;
    }
    if (IsR8G8B8(pixelFormat))
    {
        return s_formatInfo + 5;
    }
    if (IsX8R8G8B8(pixelFormat))
    {
        return s_formatInfo + 6;
    }
    if (IsA4R4G4B4(pixelFormat))
    {
        return s_formatInfo + 7;
    }
    if (IsFloatFourCC(pixelFormat))
    {
        return s_formatInfo + 8;
    }
    return IsL8(pixelFormat) ? s_formatInfo + 9 : 0;
}
} // namespace TexManager

// FUNCTION: 0x0084B1B0
unsigned int TexManager::LargestPowerOfTwoBelow(unsigned int n)
{
    unsigned int power = 1;
    unsigned int nextPower = 2;
    if (nextPower >= n)
    {
        return power;
    }
    do
    {
        nextPower = nextPower * 2;
        power = power * 2;
    } while (nextPower < n);
    return power;
}

// FUNCTION: 0x0084B1D0
Graphics::TextureVolume *TexManager::CreateVolumeTextureFallback(const DDSFileHeader *header, unsigned size,
                                                                 Graphics::GraphicsDriver *device,
                                                                 const DDSFormat *formatInfo, int)
{
    int levels = 1;
    unsigned int width = header->width;
    unsigned int height = header->height;
    unsigned int depth = header->depth;
    if ((header->flags & DDS::kDdsdMipMapCount) != 0)
    {
        levels = header->mipCount;
    }
    unsigned int maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if ((maxExtent & (maxExtent - 1)) != 0)
    {
        maxExtent = LargestPowerOfTwoBelow(maxExtent);
    }
    if (width >= maxExtent)
    {
        width = maxExtent;
    }
    if (height >= maxExtent)
    {
        height = maxExtent;
    }
    if (depth >= maxExtent)
    {
        depth = maxExtent;
    }
    // The fallback walks the largest dimension down to zero but passes the original level count.
    if (levels != 1)
    {
        unsigned int extent;
        if (width > (height > depth ? height : depth))
        {
            extent = width;
        }
        else
        {
            extent = height > depth ? height : depth;
        }
        while (extent > 0)
            extent >>= 1;
    }
    return device->CreateVolumeTextureFromMemory(width, height, depth, levels, 0, formatInfo->driverFormat, header,
                                                 size);
}

// FUNCTION: 0x0084B280
Graphics::Texture2D *TexManager::CreateTexture2DFromDDS(const DDSFileHeader *header, unsigned size,
                                                        Graphics::GraphicsDriver *device, const DDSFormat *format,
                                                        int pool)
{
    int maxSkip = TextureManager::Get()->GetMipSkip();
    unsigned int width = header->width;
    unsigned int height = header->height;
    unsigned int mips = 1;
    if (header->flags & DDS::kDdsdMipMapCount)
    {
        mips = header->mipCount;
    }
    const unsigned char *src = header->PixelData();
    unsigned int count = format->sourceBytes * height * width;
    unsigned int skip = maxSkip - 1;
    if (mips > skip && skip > 0)
    {
        do
        {
            src += count;
            width = (width + 1) >> 1;
            height = (height + 1) >> 1;
            count = format->sourceBytes * height * width;
            mips--;
            skip--;
        } while (skip != 0);
    }
    if (width != 0 && height != 0)
    {
        TextureManager *mgr = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(
            mgr->GetTexturePool()->AcquireTexture(width, height, mips, format->driverFormat, pool));
        if (tex != 0)
        {
            for (unsigned int level = 0; level < mips; level++)
            {
                Graphics::LockedRect lr;
                RECT rc;
                rc.top = 0;
                rc.left = 0;
                rc.bottom = height;
                rc.right = width;
                tex->LockLevel(level, &rc, &lr, 0);
                unsigned char *dst = static_cast<unsigned char *>(lr.pBits);
                if (format->id == DDSFormat::R8G8B8)
                {
                    unsigned int dstOffset = 0;
                    for (unsigned int srcOffset = 0; srcOffset < count; srcOffset += format->sourceBytes)
                    {
                        memcpy(dst + dstOffset, src + srcOffset, 3);
                        dstOffset += format->destinationBytes;
                    }
                }
                else
                {
                    memcpy(dst, src, count);
                }
                tex->UnlockLevel(level);
                src += count;
                width = (width + 1) >> 1;
                height = (height + 1) >> 1;
                count = format->sourceBytes * height * width;
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084B450
Graphics::TextureCubeMap *TexManager::CreateCubeTextureFromDDS(const DDSFileHeader *header, unsigned size,
                                                               Graphics::GraphicsDriver *device,
                                                               const DDSFormat *format, int pool)
{
    unsigned levels = 1;
    if (header->flags & DDS::kDdsdMipMapCount)
    {
        levels = header->mipCount;
    }

    unsigned edge = header->width;
    if (edge > device->GetCapabilities()->maxTextureWidth || edge > device->GetCapabilities()->maxTextureHeight)
    {
        return 0;
    }
    Graphics::TextureCubeMap *texture =
        device->CreateTextureCubeMap(header->width, levels, 0, format->driverFormat, pool);
    if (!texture)
    {
        return 0;
    }

    const unsigned char *src = header->PixelData();
    Graphics::LockedRect locked;
    RECT rect;
    unsigned face = 0;
    do
    {
        // All ten formats in DDS::GetFormatInfo have a positive byte count.
        __assume(format->sourceBytes > 0);
        unsigned width = header->width;
        unsigned height = header->height;
        unsigned byteCount = height * width * format->sourceBytes;
        for (unsigned level = 0; level < levels; ++level)
        {
            rect.top = 0;
            rect.left = 0;
            rect.bottom = height;
            rect.right = width;
            texture->LockFace(face, level, &rect, &locked, 0);

            unsigned char *dst = static_cast<unsigned char *>(locked.pBits);
            if (format->id == DDSFormat::R8G8B8)
            {
                unsigned dstOffset = 0;
                for (unsigned srcOffset = 0; srcOffset < byteCount; srcOffset += format->sourceBytes)
                {
                    memcpy(dst + dstOffset, src + srcOffset, 3);
                    dstOffset += format->destinationBytes;
                }
            }
            else
            {
                memcpy(dst, src, byteCount);
            }
            texture->UnlockFace(face, level);
            src += byteCount;
            unsigned halfWidth = width >> 1;
            if (halfWidth)
                width = halfWidth;
            else
                width = 1;
            unsigned halfHeight = height >> 1;
            if (halfHeight)
                height = halfHeight;
            else
                height = 1;
            __assume(format->sourceBytes > 0);
            byteCount = height * width * format->sourceBytes;
        }
    } while (++face < 6);
    return texture;
}

// FUNCTION: 0x0084B630
Graphics::TextureVolume *TexManager::CreateVolumeTextureFromDDS(const DDSFileHeader *header, unsigned size,
                                                                Graphics::GraphicsDriver *device,
                                                                const DDSFormat *format, int pool)
{
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    unsigned levels = 1;
    if (header->flags & DDS::kDdsdMipMapCount)
    {
        levels = header->mipCount;
    }
    unsigned maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if (width > maxExtent || height > maxExtent || depth > maxExtent)
    {
        return CreateVolumeTextureFallback(header, size, device, format, pool);
    }

    unsigned byteCount = depth * height * width * format->destinationBytes;
    Graphics::TextureVolume *texture =
        device->CreateVolumeTexture(width, height, depth, levels, 0, format->driverFormat);
    if (!texture)
    {
        return 0;
    }

    const unsigned char *src = header->PixelData();
    for (unsigned level = 0; level < levels; ++level)
    {
        D3DBOX box;
        box.Left = 0;
        box.Top = 0;
        box.Front = 0;
        box.Right = width;
        box.Bottom = height;
        box.Back = depth;
        Graphics::LockedBox locked;
        texture->Lock(level, &box, &locked, 0);
        memcpy(locked.pBits, src, byteCount);
        texture->Unlock(level);

        unsigned halfWidth = width >> 1;
        if (halfWidth)
            width = halfWidth;
        else
            width = 1;
        unsigned halfHeight = height >> 1;
        if (halfHeight)
            height = halfHeight;
        else
            height = 1;
        unsigned halfDepth = depth >> 1;
        if (halfDepth)
            depth = halfDepth;
        else
            depth = 1;
        src += byteCount;
        byteCount = depth * height * width * format->destinationBytes;
    }
    return texture;
}

// FUNCTION: 0x0084B7C0
Graphics::TextureInternal *__cdecl TexManager::CreateUncompressedTextureFromDDS(const DDSFileHeader *dds, unsigned size,
                                                                                Graphics::GraphicsDriver *device,
                                                                                const DDSFormat *formatInfo, int pool)
{
    bool isVolume = TexManager::DDS::IsVolume(dds);
    if (TexManager::DDS::IsCubeMap(dds->caps))
    {
        return TexManager::CreateCubeTextureFromDDS(dds, size, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateVolumeTextureFromDDS(dds, size, device, formatInfo, pool);
    }
    return TexManager::CreateTexture2DFromDDS(dds, size, device, formatInfo, pool);
}

// FUNCTION: 0x0084B800
Graphics::Texture2D *TexManager::CreateCompressedTexture2DFromDDS(const DDSFileHeader *header, unsigned,
                                                                  Graphics::GraphicsDriver *device,
                                                                  const DDSFormat *format, int keepSmallMips)
{
    unsigned int mips = 1;
    unsigned int width = header->width;
    unsigned int height = header->height;
    if ((header->flags & DDS::kDdsdMipMapCount) != 0)
    {
        mips = header->mipCount;
    }
    if (keepSmallMips == 0)
    {
        for (;;)
        {
            if ((width >> (mips - 1)) >= 4 && (height >> (mips - 1)) >= 4)
            {
                break;
            }
            mips--;
        }
    }
    unsigned int byteCount =
        ((MaxU(format->blockDim, width) / format->blockDim) * MaxU(format->blockDim, height) / format->blockDim) *
        format->destinationBytes;

    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    int mipSkip = tm->GetMipSkip();
    int scaledWidth = width << (mipSkip - 1);
    int scaledHeight = height << (mipSkip - 1);
    int maxWidth = device->GetCapabilities()->maxTextureWidth;
    int maxHeight = device->GetCapabilities()->maxTextureHeight;
    while (scaledWidth > maxWidth || scaledHeight > maxHeight)
    {
        mipSkip++;
        scaledWidth = scaledWidth / 2;
        scaledHeight = scaledHeight / 2;
    }

    const unsigned char *src = header->PixelData();
    unsigned int i;
    unsigned int skipCount = mipSkip - 1;
    if (mips > skipCount)
    {
        i = 0;
        if (skipCount > 0)
        {
            do
            {
                unsigned int halfWidth = width >> 1;
                if ((halfWidth & 3) != 0)
                {
                    break;
                }
                unsigned int halfHeight = height >> 1;
                if ((halfHeight & 3) != 0)
                {
                    break;
                }
                if (halfWidth > 0)
                    width = halfWidth;
                else
                    width = 1;
                if (halfHeight > 0)
                    height = halfHeight;
                else
                    height = 1;
                src += byteCount;
                byteCount = ((MaxU(format->blockDim, width) / format->blockDim) * MaxU(format->blockDim, height) /
                             format->blockDim) *
                            format->destinationBytes;
                mips--;
                i++;
            } while (i < skipCount);
        }
    }

    if (width != 0 && height != 0)
    {
        TextureManager *tm2 = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(
            tm2->GetTexturePool()->AcquireTexture(width, height, mips, format->driverFormat, keepSmallMips));
        if (tex != 0)
        {
            unsigned int k = 0;
            if (mips > 0)
            {
                do
                {
                    RECT rc;
                    rc.bottom = height;
                    rc.top = 0;
                    rc.left = 0;
                    rc.right = width;
                    Graphics::LockedRect lr;
                    tex->LockLevel(k, &rc, &lr, 0);
                    unsigned int across = (format->blockDim - rc.left + rc.right - 1) / format->blockDim;
                    unsigned int rowBytes = across * format->destinationBytes;
                    unsigned char *bits = static_cast<unsigned char *>(lr.pBits);
                    const unsigned char *rowSrc = src;
                    for (unsigned int r = 0; r < (format->blockDim - rc.top + rc.bottom - 1) / format->blockDim; ++r)
                    {
                        memcpy(bits, rowSrc, rowBytes);
                        bits += lr.Pitch;
                        rowSrc += rowBytes;
                    }
                    tex->UnlockLevel(k);
                    unsigned int halfWidth = width >> 1;
                    if (halfWidth)
                        width = halfWidth;
                    else
                        width = 1;
                    unsigned int halfHeight = height >> 1;
                    if (halfHeight)
                        height = halfHeight;
                    else
                        height = 1;
                    src += byteCount;
                    byteCount = ((MaxU(format->blockDim, width) / format->blockDim) * MaxU(format->blockDim, height) /
                                 format->blockDim) *
                                format->destinationBytes;
                } while (++k < mips);
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084BB30
Graphics::TextureInternal *TexManager::CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *header, unsigned size,
                                                                            Graphics::GraphicsDriver *device,
                                                                            const DDSFormat *format, int pool)
{
    unsigned levels = 1;
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    if (header->flags & DDS::kDdsdMipMapCount)
        levels = header->mipCount;
    unsigned maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if (width > maxExtent || height > maxExtent || depth > maxExtent)
        return CreateVolumeTextureFallback(header, size, device, format, pool);

    unsigned byteCount = (MaxU(format->blockDim, width) / format->blockDim * MaxU(format->blockDim, height) /
                          format->blockDim * MaxU(format->blockDim, depth) / format->blockDim) *
                         format->destinationBytes;
    const unsigned char *src = header->PixelData();
    Graphics::TextureVolume *texture =
        device->CreateVolumeTexture(width, height, depth, levels, 0, format->driverFormat);
    if (!texture)
        return 0;

    Graphics::LockedBox locked;
    D3DBOX box;
    for (unsigned level = 0; level < levels; ++level)
    {
        box.Left = 0;
        box.Top = 0;
        box.Front = 0;
        box.Right = width;
        box.Bottom = height;
        box.Back = depth;
        texture->Lock(level, &box, &locked, 0);
        memcpy(locked.pBits, src, byteCount);
        texture->Unlock(level);
        unsigned halfWidth = width >> 1;
        width = halfWidth ? halfWidth : 1;
        unsigned halfHeight = height >> 1;
        height = halfHeight ? halfHeight : 1;
        unsigned halfDepth = depth >> 1;
        depth = halfDepth ? halfDepth : 1;
        src += byteCount;
        byteCount = (MaxU(format->blockDim, width) / format->blockDim * MaxU(format->blockDim, height) /
                     format->blockDim * MaxU(format->blockDim, depth) / format->blockDim) *
                    format->destinationBytes;
    }
    return texture;
}

// The linker folds this virtual with other functions returning false.
bool TexManager::DDSResourceHelper::InPlace()
{
    return false;
}

namespace TexManager
{
// The first face size reads the saved height after checking the mip dimensions.
static inline unsigned int CompressedSize(unsigned int width, const volatile unsigned int &storedHeight,
                                          const DDSFormat *format)
{
    unsigned int blockSize = format->blockDim;
    unsigned int paddedWidth = blockSize;
    if (blockSize <= width)
        paddedWidth = width;
    unsigned int paddedHeight = storedHeight;
    if (blockSize > paddedHeight)
        paddedHeight = blockSize;
    return (((paddedWidth / blockSize) * paddedHeight) / blockSize) * format->destinationBytes;
}

// FUNCTION: 0x0084BD50
Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *header, unsigned size,
                                                             Graphics::GraphicsDriver *device, const DDSFormat *format,
                                                             int keepSmallMips)
{
    unsigned int levels = 1;
    unsigned int initialHeight = header->height;
    unsigned int height = initialHeight;
    unsigned width = header->width;
    if (width <= device->GetCapabilities()->maxTextureWidth &&
        initialHeight <= device->GetCapabilities()->maxTextureHeight)
    {
        if (header->flags & DDS::kDdsdMipMapCount)
            levels = header->mipCount;
        if (!keepSmallMips)
        {
            while ((width >> (levels - 1)) < 4 || (initialHeight >> (levels - 1)) < 4)
                --levels;
        }

        unsigned int initialCount = CompressedSize(width, height, format);
        Graphics::TextureCubeMap *texture =
            device->CreateTextureCubeMap(header->width, levels, 0, format->driverFormat, keepSmallMips);
        if (texture)
        {
            const unsigned char *source = header->PixelData();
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
                    texture->LockFace(face, level, &region, &locked, 0);
                    memcpy(locked.pBits, source, count);
                    texture->UnlockFace(face, level);
                    int halfWidth = mipWidth >> 1;
                    if (halfWidth > 0)
                        mipWidth = halfWidth;
                    else
                        mipWidth = 1;
                    int halfHeight = height >> 1;
                    if (halfHeight > 0)
                        height = halfHeight;
                    else
                        height = 1;
                    source += count;
                    count = ((MaxU(format->blockDim, mipWidth) / format->blockDim) * MaxU(format->blockDim, height) /
                             format->blockDim) *
                            format->destinationBytes;
                }
            }
            return texture;
        }
    }
    return 0;
}

} // namespace TexManager

// FUNCTION: 0x0084BF60
Graphics::TextureInternal *__cdecl TexManager::CreateCompressedTextureFromDDS(const DDSFileHeader *dds, unsigned size,
                                                                              Graphics::GraphicsDriver *device,
                                                                              const DDSFormat *formatInfo, int pool)
{
    bool isVolume = TexManager::DDS::IsVolume(dds);
    if (TexManager::DDS::IsCubeMap(dds->caps))
    {
        return TexManager::CreateCompressedCubeTextureFromDDS(dds, size, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateCompressedVolumeTextureFromDDS(dds, size, device, formatInfo, pool);
    }
    return TexManager::CreateCompressedTexture2DFromDDS(dds, size, device, formatInfo, pool);
}

// FUNCTION: 0x0084BFA0
Graphics::TextureInternal *TexManager::MakeTexture(const DDSFileHeader *header, unsigned size,
                                                   Graphics::GraphicsDriver *device, int pool)
{
    if (header->magic == DDS::kDdsMagic && header->size == DDS::kDdsHeaderSize &&
        (header->flags & DDS::kDdsdPixelFormat) != 0 && (header->flags & DDS::kDdsdCaps) != 0)
    {
        const DDSFormat *formatInfo = DDS::GetFormatInfo(&header->pixelFormat);
        if (formatInfo != 0)
        {
            if (DDS::IsCompressedFormatId(formatInfo->id) == true)
            {
                return CreateCompressedTextureFromDDS(header, size, device, formatInfo, pool);
            }
            return CreateUncompressedTextureFromDDS(header, size, device, formatInfo, pool);
        }
    }
    return 0;
}
