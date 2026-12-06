// The original translation unit of the object 0x0084AC60..0x0084C010 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "TexManager/DDSResourceHelper.h"
#include "TexManager/TextureLoadTaskPool.h"
#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "TexManager/DDS.h"
#include "TexManager/TexturePool.h"
#include "TexManager/TextureLoadTask.h"
#include "TexManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/ThreadManager.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArrayOps.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/Texture.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include "ResourceHandle.h"
#include "dao_vc8_intrin.h"
#include <d3d9.h>
#include <ddraw.h>
#include <new>
#include <string.h>
#include <windows.h>

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

template __declspec(noinline) TexManager::TextureLoadTask *&stdext::hash_map<
    ECBase::ECString, TexManager::TextureLoadTask *>::operator[](const ECBase::ECString &);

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

Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int);

Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *, const void *,
                                                             Graphics::GraphicsDriver *, const DDSFormat *, int);

void *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                           const DDSFormat *, int);

static __forceinline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}
} // namespace TexManager

// 0x00844F90 and 0x00844FA0 (folded getters), out of line but visible to the callers below.
__declspec(noinline) inline int TexManager::TextureManager::GetMipSkip()
{
    return mipSkip;
}

__declspec(noinline) inline TexManager::TexturePool *TexManager::TextureManager::GetTexturePool()
{
    return texturePool;
}

TexManager::DDSResourceHelper *CreateDDSResourceHelper()
{
    return new TexManager::DDSResourceHelper();
}

static __forceinline unsigned CompressedVolumeSize(unsigned width, unsigned height, unsigned depth,
                                                   const TexManager::DDSFormat *format)
{
    unsigned block = format->blockDim;
    unsigned x = block;
    if (block <= width)
        x = width;
    unsigned y = block;
    if (block <= height)
        y = height;
    unsigned z = block;
    if (block <= depth)
        z = depth;
    return (((x / format->blockDim * y) / format->blockDim * z) / format->blockDim) * format->dstBpp;
}

static __forceinline Graphics::TextureVolume *CreateVolume(Graphics::GraphicsDriver *device, unsigned width,
                                                           unsigned height, const unsigned *depth, unsigned levels,
                                                           const TexManager::DDSFormat *format)
{
    return device->CreateVolumeTexture(width, height, *depth, levels, 0, format->format);
}

// From src/Rendering/0x0084AC60_TexManager_TextureLoadTaskPool_AllocateTask.cpp
// FUNCTION: 0x0084AC60
TexManager::TextureLoadTask *TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask *t = Acquire();
    if (t)
    {
        new (t) TextureLoadTask();
    }
    return t;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x0084ACC0
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::PendingLoads::QueueLoad(ECBase::ECString *name,
                                                                                        int flag,
                                                                                        const Resources &resource)
{
    Graphics::Texture *tex = 0;
    ECBase::ECString lowered = ((ECBase::ECString *)name)->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0)
    {
        return Multithreading::SynchSafePointer<Graphics::Texture>(0);
    }
    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    tex->SetNativeTexture(tm->submitResource);
    tex->ownsNative = false;
    Multithreading::SynchSafePointer<Graphics::Texture> texture(tex);
    if (map.size() >= 0x400)
        WaitAndClear();
    TextureLoadTask *task = static_cast<TextureLoadTaskPool *>(&pool)->AllocateTask();
    if (task != 0)
    {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1)
            task->name.append(L".dds");
        task->texture = texture;
        task->flag = flag;
        task->res = resource;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        map[lowered] = task;
    }
    return texture;
}

// FUNCTION: 0x0084AE70
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT1(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x31545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AE90
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT3(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int *)(p + 8) == 0x33545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AEB0
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT5(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x35545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AED0
__declspec(noinline) bool __cdecl TexManager::DDS::IsATI2(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x32495441)
        return true;
    return false;
}

// FUNCTION: 0x0084AEF0
__declspec(noinline) bool __cdecl TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
    if (formatId == 0 || formatId == 1 || formatId == 2 || formatId == 9)
        return true;
    return false;
}

// FUNCTION: 0x0084AF10
__declspec(noinline) bool __cdecl TexManager::DDS::IsA8R8G8B8(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((*(const unsigned int *)(p + 4) & 0x40) != 0 && (*(const unsigned int *)(p + 4) & 1) != 0 &&
        *(const int *)(p + 0xc) == 0x20 && *(const int *)(p + 0x10) == 0xff0000 && *(const int *)(p + 0x14) == 0xff00 &&
        *(const int *)(p + 0x18) == 0xff && *(const int *)(p + 0x1c) == (int)0xff000000)
        return true;
    return false;
}

// FUNCTION: 0x0084AF60
__declspec(noinline) bool __cdecl TexManager::DDS::IsR8G8B8(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((*(const unsigned int *)(p + 4) & 0x40) != 0 && (*(const unsigned int *)(p + 4) & 1) == 0 &&
        *(const int *)(p + 0xc) == 0x18 && *(const int *)(p + 0x10) == 0xff0000 && *(const int *)(p + 0x14) == 0xff00 &&
        *(const int *)(p + 0x18) == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFA0
__declspec(noinline) bool __cdecl TexManager::DDS::IsX8R8G8B8(const void *ddspf)
{
    const unsigned int *p = (const unsigned int *)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) == 0 && p[3] == 0x20 && p[4] == 0xff0000 && p[5] == 0xff00 && p[6] == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFE0
__declspec(noinline) bool __cdecl TexManager::DDS::IsA4R4G4B4(const void *ddspf)
{
    const unsigned int *p = (const unsigned int *)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) != 0 && p[3] == 0x10 && p[4] == 0xf00 && p[5] == 0xf0 && p[6] == 0xf &&
        p[7] == 0xf000)
        return true;
    return false;
}

// FUNCTION: 0x0084B020
__declspec(noinline) bool __cdecl TexManager::DDS::IsFloatFourCC(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && (p[8] & 0x71) != 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B040
__declspec(noinline) bool __cdecl TexManager::DDS::IsL8(const void *ddspf)
{
    const int *p = (const int *)ddspf;
    if (p[3] == 8 && p[4] == 0xff && p[5] == 0 && p[6] == 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B070
__declspec(noinline) bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int *caps)
{
    if ((caps[0] & 8) != 0)
    {
        unsigned int f = caps[1];
        if ((f & 0x200) != 0 && (f & 0x400) != 0 && (f & 0x800) != 0 && (f & 0x1000) != 0 && (f & 0x2000) != 0 &&
            (f & 0x4000) != 0 && (f & 0x8000) != 0)
            return true;
    }
    return false;
}

// FUNCTION: 0x0084B0C0
__declspec(noinline) bool __cdecl TexManager::DDS::IsVolume(const unsigned char *ddsHeader)
{
    const unsigned int *p = (const unsigned int *)ddsHeader;
    if ((p[0x70 / 4] & 0x200000) != 0 && p[0x18 / 4] > 0)
    {
        if (p[0x18 / 4] == 1)
            return false;
        return true;
    }
    return false;
}

namespace TexManager
{
// FUNCTION: 0x0084B0E0
unsigned int *__cdecl DDS::GetFormatInfo(const void *pixelFormat)
{
    static const unsigned int s_formatInfo[50] = {
        0, 0x16, 4, 8, 8, 1, 0x18, 4, 0x10, 0x10, 2, 0x1A, 4, 0x10, 0x10, 9, 0x28, 4, 0x10, 0x10, 3, 3,   1, 4, 4,
        4, 4,    1, 3, 4, 5, 4,    1, 4,    4,    6, 0x25, 1, 2,    2,    7, 0x21, 1, 8,    8,    8, 0xC, 1, 1, 1};
    if (IsDXT1(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo);
    }
    if (IsDXT3(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 5);
    }
    if (IsDXT5(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 10);
    }
    if (IsATI2(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 15);
    }
    if (IsA8R8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 20);
    }
    if (IsR8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 25);
    }
    if (IsX8R8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 30);
    }
    if (IsA4R4G4B4(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 35);
    }
    if (IsFloatFourCC(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 40);
    }
    unsigned int mask = IsL8(pixelFormat) ? 0xffffffffu : 0u;
    return (unsigned int *)(mask & (unsigned int)(s_formatInfo + 45));
}
} // namespace TexManager

// FUNCTION: 0x0084B1B0
unsigned int TexManager::LargestPowerOfTwoBelow(unsigned int n)
{
    unsigned int uVar1 = 1;
    unsigned int uVar2 = 2;
    if (uVar2 >= n)
    {
        return uVar1;
    }
    do
    {
        uVar2 = uVar2 * 2;
        uVar1 = uVar1 * 2;
    } while (uVar2 < n);
    return uVar1;
}

// FUNCTION: 0x0084B1D0
Graphics::TextureVolume *TexManager::CreateVolumeTextureFallback(const DDSFileHeader *h, const void *data,
                                                                 Graphics::GraphicsDriver *device,
                                                                 const DDSFormat *formatInfo, int)
{
    int levels = 1;
    unsigned int uVar5 = h->width;
    unsigned int uVar4 = h->height;
    unsigned int uVar6 = h->depth;
    if ((h->flags & 0x20000) != 0)
    {
        levels = h->mipCount;
    }
    unsigned int uVar3 = device->GetCapabilities()->maxVolumeExtent;
    if ((uVar3 & (uVar3 - 1)) != 0)
    {
        uVar3 = LargestPowerOfTwoBelow(uVar3);
    }
    if (uVar5 >= uVar3)
    {
        uVar5 = uVar3;
    }
    if (uVar4 >= uVar3)
    {
        uVar4 = uVar3;
    }
    if (uVar6 >= uVar3)
    {
        uVar6 = uVar3;
    }
    if (levels != 1)
    {
        unsigned int mx = uVar4 > uVar6 ? uVar4 : uVar6;
        unsigned int m;
        if (uVar5 > (uVar4 > uVar6 ? uVar4 : uVar6))
        {
            m = uVar5;
        }
        else
        {
            m = uVar4 > uVar6 ? uVar4 : uVar6;
        }
        for (; m > 0; m = m >> 1)
        {
        }
    }
    return device->CreateVolumeTextureFromMemory(uVar5, uVar4, uVar6, levels, 0, formatInfo->format, h,
                                                 reinterpret_cast<unsigned>(data));
}

// FUNCTION: 0x0084B280
Graphics::Texture2D *TexManager::CreateTexture2DFromDDS(const DDSFileHeader *h, const void *data,
                                                        Graphics::GraphicsDriver *device, const DDSFormat *fi, int arg5)
{
    int maxSkip = TextureManager::Get()->GetMipSkip();
    unsigned int width = h->width;
    unsigned int height = h->height;
    unsigned int mips = 1;
    if (h->flags & 0x20000)
    {
        mips = h->mipCount;
    }
    const char *src = reinterpret_cast<const char *>(h) + 0x80;
    unsigned int count = fi->bpp * height * width;
    unsigned int skip = maxSkip - 1;
    if (mips > skip && skip > 0)
    {
        do
        {
            src += count;
            width = (width + 1) >> 1;
            height = (height + 1) >> 1;
            count = fi->bpp * height * width;
            mips--;
            skip--;
        } while (skip != 0);
    }
    if (width != 0 && height != 0)
    {
        TextureManager *mgr = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(static_cast<Graphics::TextureInternal *>(
            mgr->GetTexturePool()->AcquireTexture(width, height, mips, fi->format, arg5)));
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
                char *dst = (char *)lr.bits;
                if (fi->id == 4)
                {
                    int j = 0;
                    for (unsigned int i = 0; i < count; i += fi->bpp)
                    {
                        memcpy(dst + j, src + i, 3);
                        j += fi->dstBpp;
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
                count = fi->bpp * height * width;
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084B450
Graphics::TextureCubeMap *TexManager::CreateCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                               Graphics::GraphicsDriver *device,
                                                               const DDSFormat *format, int pool)
{
    unsigned levels = 1;
    if (header->flags & 0x20000)
    {
        levels = header->mipCount;
    }

    unsigned edge = header->width;
    if (edge > static_cast<unsigned>(device->GetCapabilities()->maxTextureWidth) ||
        edge > static_cast<unsigned>(device->GetCapabilities()->maxTextureHeight))
    {
        return 0;
    }
    Graphics::TextureCubeMap *texture = device->CreateTextureCubeMap(header->width, levels, 0, format->format, pool);
    if (!texture)
    {
        return 0;
    }

    const unsigned char *src = reinterpret_cast<const unsigned char *>(header) + 0x80;
    struct
    {
        Graphics::LockedRect locked;
        RECT rect;
    } region;
    unsigned face = 0;
    do
    {
        __assume(format->bpp > 0);
        int width = header->width;
        int height = header->height;
        int byteCount = height * width * format->bpp;
        for (unsigned level = 0; level < levels; ++level)
        {
            region.rect.top = 0;
            region.rect.left = 0;
            region.rect.bottom = height;
            region.rect.right = width;
            texture->LockFace(face, level, reinterpret_cast<unsigned>(&region.rect),
                              reinterpret_cast<unsigned>(&region.locked), 0);

            unsigned char *dst = static_cast<unsigned char *>(region.locked.bits);
            if (format->id == 4)
            {
                unsigned dstOffset = 0;
                for (unsigned srcOffset = 0; srcOffset < static_cast<unsigned>(byteCount); srcOffset += format->bpp)
                {
                    memcpy(dst + dstOffset, src + srcOffset, 3);
                    dstOffset += format->dstBpp;
                }
            }
            else
            {
                memcpy(dst, src, byteCount);
            }
            texture->UnlockFace(face, level);
            src += byteCount;
            width = static_cast<unsigned>(width) >> 1;
            if (!width)
                width = 1;
            height = static_cast<unsigned>(height) >> 1;
            if (!height)
                height = 1;
            __assume(format->bpp > 0);
            byteCount = height * width * format->bpp;
        }
    } while (++face < 6);
    return texture;
}

// FUNCTION: 0x0084B630
Graphics::TextureVolume *TexManager::CreateVolumeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                                Graphics::GraphicsDriver *volatile device,
                                                                const DDSFormat *format, int arg5)
{
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    unsigned levels = 1;
    if (header->flags & 0x20000)
    {
        levels = header->mipCount;
    }
    unsigned maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if (width > maxExtent || height > maxExtent || depth > maxExtent)
    {
        return CreateVolumeTextureFallback(header, data, device, format, arg5);
    }

    unsigned byteCount = depth * height * width * format->dstBpp;
    Graphics::TextureVolume *created = const_cast<Graphics::GraphicsDriver *&>(device)->CreateVolumeTexture(
        width, height, depth, levels, 0, format->format);
    Graphics::TextureVolume *volatile texture = created;
    if (!created)
    {
        return 0;
    }

    const unsigned char *src = reinterpret_cast<const unsigned char *>(header) + 0x80;
    unsigned &level = reinterpret_cast<unsigned &>(const_cast<Graphics::GraphicsDriver *&>(device));
    static_cast<volatile unsigned &>(level) = 0;
    unsigned nextLevel = 0;
    if (nextLevel < levels)
    {
        do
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
            {
                width = halfWidth;
            }
            else
            {
                width = 1;
            }
            height >>= 1;
            if (!height)
                height = 1;
            depth >>= 1;
            if (!depth)
                depth = 1;
            src += byteCount;
            byteCount = depth * height * width * format->dstBpp;
            nextLevel = static_cast<volatile unsigned &>(level) + 1;
            static_cast<volatile unsigned &>(level) = nextLevel;
        } while (nextLevel < levels);
        return texture;
    }
    return created;
}

// FUNCTION: 0x0084B7C0
void *__cdecl TexManager::CreateUncompressedTextureFromDDS(const DDSFileHeader *dds, const void *data,
                                                           Graphics::GraphicsDriver *device,
                                                           const DDSFormat *formatInfo, int pool)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char *)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int *)((char *)dds + 0x6c)))
    {
        return TexManager::CreateCubeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateVolumeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    return TexManager::CreateTexture2DFromDDS(dds, data, device, formatInfo, pool);
}

// FUNCTION: 0x0084B800
Graphics::Texture2D *TexManager::CreateCompressedTexture2DFromDDS(const DDSFileHeader *h, const void *data,
                                                                  Graphics::GraphicsDriver *device, const DDSFormat *fi,
                                                                  int keepSmallMips)
{
    int n;
    unsigned int mips = 1;
    unsigned int W = h->width;
    unsigned int H = h->height;
    if ((h->flags & 0x20000) != 0)
    {
        mips = h->mipCount;
    }
    if (keepSmallMips == 0)
    {
        for (;;)
        {
            if ((W >> (mips - 1)) >= 4 && (H >> (mips - 1)) >= 4)
            {
                break;
            }
            mips--;
        }
    }
    unsigned int size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;

    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    n = tm->GetMipSkip();
    int lw = (int)W << (n - 1);
    int lh = (int)H << (n - 1);
    Graphics::GraphicsDriver *dev = device;
    int lim1 = dev->GetCapabilities()->maxTextureWidth;
    int lim2 = dev->GetCapabilities()->maxTextureHeight;
    while (lw > lim1 || lh > lim2)
    {
        n++;
        lw = lw / 2;
        lh = lh / 2;
    }

    const char *pSrc = reinterpret_cast<const char *>(h) + 0x80;
    unsigned int i;
    unsigned int nm1 = (unsigned int)(n - 1);
    if (mips > nm1)
    {
        i = 0;
        if (nm1 > 0)
        {
            do
            {
                unsigned int w2 = W >> 1;
                if ((w2 & 3) != 0)
                {
                    break;
                }
                unsigned int h2 = H >> 1;
                if ((h2 & 3) != 0)
                {
                    break;
                }
                if (w2 > 0)
                    W = w2;
                else
                    W = 1;
                if (h2 > 0)
                    H = h2;
                else
                    H = 1;
                pSrc += size;
                size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;
                mips--;
                i++;
            } while (i < nm1);
        }
    }

    if (W != 0 && H != 0)
    {
        TextureManager *tm2 = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(static_cast<Graphics::TextureInternal *>(
            tm2->GetTexturePool()->AcquireTexture(W, H, mips, fi->format, keepSmallMips)));
        if (tex != 0)
        {
            unsigned int k = 0;
            if (mips > 0)
            {
                do
                {
                    RECT rc;
                    rc.bottom = H;
                    rc.top = 0;
                    rc.left = 0;
                    rc.right = W;
                    Graphics::LockedRect lr;
                    tex->LockLevel(k, &rc, &lr, 0);
                    unsigned int across = (fi->blockDim - rc.left + rc.right - 1) / fi->blockDim;
                    unsigned int rowBytes = across * fi->dstBpp;
                    char *bits = (char *)lr.bits;
                    const char *rowSrc = pSrc;
                    for (unsigned int r = 0; r < (fi->blockDim - rc.top + rc.bottom - 1) / fi->blockDim; ++r)
                    {
                        memcpy(bits, rowSrc, rowBytes);
                        bits += lr.pitch;
                        rowSrc += rowBytes;
                    }
                    tex->UnlockLevel(k);
                    unsigned int w2 = W >> 1;
                    if (w2)
                        W = w2;
                    else
                        W = 1;
                    unsigned int h2 = H >> 1;
                    if (h2)
                        H = h2;
                    else
                        H = 1;
                    pSrc += size;
                    size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;
                } while (++k < mips);
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084BB30
void *TexManager::CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                       Graphics::GraphicsDriver *device, const DDSFormat *format,
                                                       int pool)
{
    unsigned levels = 1;
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    if (header->flags & 0x20000)
        levels = header->mipCount;

    unsigned checkedDepth;
    unsigned maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if (width > maxExtent || height > maxExtent || (checkedDepth = static_cast<volatile unsigned &>(depth)) > maxExtent)
    {
        int fallbackPool = static_cast<int volatile &>(pool);
        const DDSFormat *fallbackFormat = static_cast<const DDSFormat *volatile &>(format);
        const void *fallbackData = static_cast<const void *volatile &>(data);
        return CreateVolumeTextureFallback(header, fallbackData, device, fallbackFormat, fallbackPool);
    }

    unsigned byteCount = CompressedVolumeSize(width, height, checkedDepth, format);
    const unsigned char *src =
        reinterpret_cast<const unsigned char *>(header) + sizeof(header->magic) + sizeof(DDSURFACEDESC2);
    Graphics::TextureVolume *created = CreateVolume(static_cast<Graphics::GraphicsDriver *const volatile &>(device),
                                                    width, height, &depth, levels, format);
    Graphics::TextureVolume *texture = created;
    if (!created)
        return 0;

    Graphics::LockedBox locked;
    D3DBOX box;
    volatile unsigned level = 0;
    unsigned nextLevel = 0;
    if (nextLevel < levels)
    {
        do
        {
            box.Left = 0;
            box.Top = 0;
            box.Front = 0;
            box.Right = width;
            box.Bottom = height;
            box.Back = depth;
            texture->Lock(const_cast<unsigned &>(level), &box, &locked, 0);
            memcpy(locked.pBits, src, byteCount);
            texture->Unlock(const_cast<unsigned &>(level));

            unsigned halfWidth = width >> 1;
            if (halfWidth)
                width = halfWidth;
            else
                width = 1;
            unsigned halfHeight = height >> 1;
            height = halfHeight;
            _ReadWriteBarrier();
            if (!halfHeight)
                height = 1;
            unsigned halfDepth = depth >> 1;
            if (halfDepth)
            {
                depth = halfDepth;
            }
            else
            {
                depth = 1;
                _ReadBarrier();
            }
            unsigned nextDepth = depth;
            src += byteCount;
            byteCount = CompressedVolumeSize(width, height, nextDepth, format);
            nextLevel = level + 1;
            level = nextLevel;
        } while (nextLevel < levels);
        return texture;
    }
    return created;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool TexManager::DDSResourceHelper::InPlace()
{
    return false;
}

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

// From src/Rendering/0x0084BD50_TexManager_CreateCompressedCubeTextureFromDDS.cpp
// FUNCTION: 0x0084BD50
Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                             Graphics::GraphicsDriver *device, const DDSFormat *fmt,
                                                             int keepSmallMips)
{
    unsigned int levels = 1;
    unsigned int initialHeight = header->height;
    unsigned int height = initialHeight;
    unsigned int width = header->width;
    if (width <= (unsigned int)device->GetCapabilities()->maxTextureWidth &&
        initialHeight <= (unsigned int)device->GetCapabilities()->maxTextureHeight)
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

// FUNCTION: 0x0084BF60
void *__cdecl TexManager::CreateCompressedTextureFromDDS(const DDSFileHeader *dds, const void *data,
                                                         Graphics::GraphicsDriver *device, const DDSFormat *formatInfo,
                                                         int pool)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char *)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int *)((char *)dds + 0x6c)))
    {
        return TexManager::CreateCompressedCubeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateCompressedVolumeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    return TexManager::CreateCompressedTexture2DFromDDS(dds, data, device, formatInfo, pool);
}

// FUNCTION: 0x0084BFA0
void *TexManager::MakeTexture(const DDSFileHeader *header, const void *data, Graphics::GraphicsDriver *device, int pool)
{
    if (header->magic == 0x20534444 && header->size == 0x7c && (header->flags & 0x1000) != 0 &&
        (header->flags & 1) != 0)
    {
        const DDSFormat *formatInfo =
            reinterpret_cast<const DDSFormat *>(DDS::GetFormatInfo(reinterpret_cast<const char *>(header) + 0x4C));
        if (formatInfo != 0)
        {
            if (DDS::IsCompressedFormatId(formatInfo->id) == true)
            {
                return CreateCompressedTextureFromDDS(header, data, device, formatInfo, pool);
            }
            return CreateUncompressedTextureFromDDS(header, data, device, formatInfo, pool);
        }
    }
    return 0;
}
