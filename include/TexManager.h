#pragma once
#include "TexManager/TextureManager.h"
namespace Graphics { class TextureInternal; }

namespace Graphics
{
class GraphicsDriver;
class Texture2D;
class TextureCubeMap;
class TextureVolume;
} // namespace Graphics

namespace TexManager
{
// These fields are the fixed-width prefix of the DDS file header, including its
// magic.
struct DDSPixelFormat
{
    unsigned size, flags, fourCC, rgbBitCount, rMask, gMask, bMask, aMask;
};
struct DDSFileHeader
{
    unsigned magic, size, flags, height, width, pitch, depth, mipCount;
    unsigned reserved1[11];
    DDSPixelFormat pixelFormat;    // +0x4C
    unsigned caps[4];              // +0x6C
    unsigned reserved2;
};
typedef char DDSFileHeader_size_0x80[sizeof(DDSFileHeader) == 0x80 ? 1 : -1];
struct DDSFormat
{
    unsigned id;
    int format;
    unsigned blockDim, bpp, dstBpp;
};

void SetThreadLoadingName(unsigned threadId,
                          const ECBase::ECString &name); // 0x00844ED0
void EnableAsyncLoading();                               // 0x00844F30
void PreloadTexture(TextureManager::TexturePtr *resource, const void *data,
                    unsigned size);          // 0x00847770
void EnableTexturePool();                    // 0x008478F0
unsigned LargestPowerOfTwoBelow(unsigned n); // 0x0084B1B0
Graphics::Texture2D *CreateTexture2DFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                            const DDSFormat *,
                                            int); // 0x0084B280
Graphics::TextureCubeMap *CreateCubeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                   const DDSFormat *,
                                                   int); // 0x0084B450
Graphics::TextureVolume *CreateVolumeTextureFromDDS(const DDSFileHeader *, const void *,
                                                    Graphics::GraphicsDriver *volatile, const DDSFormat *,
                                                    int); // 0x0084B630
Graphics::TextureInternal *CreateUncompressedTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                       const DDSFormat *, int); // 0x0084B7C0
Graphics::Texture2D *CreateCompressedTexture2DFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                      const DDSFormat *,
                                                      int); // 0x0084B800
Graphics::TextureInternal *CreateCompressedTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *, const DDSFormat *,
                                     int);                                               // 0x0084BF60
Graphics::TextureInternal *MakeTexture(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *, int); // 0x0084BFA0
Graphics::Texture2D *CreateTextureFromTGA(void *, Graphics::GraphicsDriver *);           // 0x0084C590
} // namespace TexManager
