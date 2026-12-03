#include "TexManager/DDSResourceHelper.h"
#include "ResourceHandle.h" // verified class header (tools/adopt.py)

#include "TexManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/TextureVolume.h"
#include "Stub.h"
#include "dao_vc8_intrin.h"
#include <d3d9.h>
#include <ddraw.h>
#include <string.h>

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

namespace ECMemory
{
}

namespace Multithreading
{
template <> struct SynchSafePointer<int> : public ResourceHandle
{
    SynchSafePointer(void *object);
    void Release();
    ~SynchSafePointer()
    {
        Release();
    }
};
} // namespace Multithreading

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal *g_graphics;

// From src/Rendering/0x008455E0_TexManager_DDSResourceHelper_FreeResource.cpp
// FUNCTION: 0x008455E0
void TexManager::DDSResourceHelper::FreeResource(void *holder, unsigned a, unsigned b)
{
    if (holder != 0)
    {
        reinterpret_cast<Multithreading::SynchSafePointer<int> *>(holder)->Release();
        ::operator delete(holder);
    }
}

// From src/Rendering/0x00847670_TexManager_DDSResourceHelper_LoadResource.cpp
// FUNCTION: 0x00847670
bool __stdcall TexManager::DDSResourceHelper::LoadResource(void *ddsBytes, unsigned size, void **outObject,
                                                           unsigned *outObjectSize)
{
    unsigned char bl = g_graphics->f_c8;
    Multithreading::SynchSafePointer<int> *h = new Multithreading::SynchSafePointer<int>(0);
    *reinterpret_cast<TexManager::TextureManager::TexturePtr *>(h) =
        TexManager::TextureManager::Get()->MakeTextureHandle(this, (unsigned int)ddsBytes, 0, bl == 0);
    if (h->target != 0)
    {
        *outObject = h;
        *outObjectSize = 8;
        return true;
    }
    delete h;
    return false;
}

TexManager::DDSResourceHelper *CreateDDSResourceHelper()
{
    return new TexManager::DDSResourceHelper();
}

namespace TexManager
{
Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int);
void *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                           const DDSFormat *, int);
} // namespace TexManager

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

    D3DLOCKED_BOX locked;
    reinterpret_cast<Stub *>(&locked)->ZeroDwords_0_4_8();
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
