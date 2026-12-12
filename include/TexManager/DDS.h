#pragma once

namespace Graphics
{
class GraphicsDriver;
class Texture2D;
class TextureCubeMap;
class TextureInternal;
class TextureVolume;
} // namespace Graphics

namespace TexManager
{
struct DDSPixelFormat
{
    unsigned size;                       // +0x00
    unsigned flags;                      // +0x04
    unsigned fourCC;                     // +0x08
    unsigned rgbBitCount;                // +0x0C
    unsigned rMask, gMask, bMask, aMask; // +0x10
};

// File prefix including the four-byte magic. MakeTexture checks a 0x7C-byte DDS header
// and all six upload paths start reading image data at file offset 0x80.
struct DDSFileHeader
{
    unsigned magic;             // +0x00
    unsigned size;              // +0x04
    unsigned flags;             // +0x08
    unsigned height;            // +0x0C
    unsigned width;             // +0x10
    unsigned pitchOrLinearSize; // +0x14
    unsigned depth;             // +0x18
    unsigned mipCount;          // +0x1C
    unsigned reserved1[11];     // +0x20
    DDSPixelFormat pixelFormat; // +0x4C
    unsigned caps[4];           // +0x6C
    unsigned reserved2;         // +0x7C

    const unsigned char *PixelData() const
    {
        return reinterpret_cast<const unsigned char *>(this + 1);
    }
};

// Each 0x14-byte record in GetFormatInfo's table (0x00B2B3E0) pairs a source
// encoding with a driver format. Compressed formats use byte counts per block.
struct DDSFormat
{
    enum Id
    {
        DXT1 = 0,
        DXT3 = 1,
        DXT5 = 2,
        A8R8G8B8 = 3,
        R8G8B8 = 4,
        X8R8G8B8 = 5,
        A4R4G4B4 = 6,
        A16B16G16R16F = 7,
        L8 = 8,
        ATI2 = 9
    };

    Id id;                     // +0x00
    int driverFormat;          // +0x04
    unsigned blockDim;         // +0x08
    unsigned sourceBytes;      // +0x0C
    unsigned destinationBytes; // +0x10
};

namespace DDS
{
bool IsDXT1(const DDSPixelFormat *ddspf);                          // 0x0084AE70
bool IsDXT3(const DDSPixelFormat *ddspf);                          // 0x0084AE90
bool IsDXT5(const DDSPixelFormat *ddspf);                          // 0x0084AEB0
bool IsATI2(const DDSPixelFormat *ddspf);                          // 0x0084AED0
bool IsCompressedFormatId(unsigned int formatId);                  // 0x0084AEF0
bool IsA8R8G8B8(const DDSPixelFormat *ddspf);                      // 0x0084AF10
bool IsR8G8B8(const DDSPixelFormat *ddspf);                        // 0x0084AF60
bool IsX8R8G8B8(const DDSPixelFormat *ddspf);                      // 0x0084AFA0
bool IsA4R4G4B4(const DDSPixelFormat *ddspf);                      // 0x0084AFE0
bool IsFloatFourCC(const DDSPixelFormat *ddspf);                   // 0x0084B020
bool IsL8(const DDSPixelFormat *ddspf);                            // 0x0084B040
bool IsCubeMap(const unsigned int *caps);                          // 0x0084B070
bool IsVolume(const DDSFileHeader *ddsHeader);                     // 0x0084B0C0
const DDSFormat *GetFormatInfo(const DDSPixelFormat *pixelFormat); // 0x0084B0E0
} // namespace DDS

unsigned LargestPowerOfTwoBelow(unsigned n); // 0x0084B1B0
Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int); // 0x0084B1D0
Graphics::Texture2D *CreateTexture2DFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                            const DDSFormat *,
                                            int); // 0x0084B280
Graphics::TextureCubeMap *CreateCubeTextureFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                   const DDSFormat *,
                                                   int); // 0x0084B450
Graphics::TextureVolume *CreateVolumeTextureFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                    const DDSFormat *,
                                                    int); // 0x0084B630
Graphics::TextureInternal *CreateUncompressedTextureFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                            const DDSFormat *, int); // 0x0084B7C0
Graphics::Texture2D *CreateCompressedTexture2DFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                      const DDSFormat *,
                                                      int); // 0x0084B800
Graphics::TextureInternal *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, unsigned,
                                                                Graphics::GraphicsDriver *, const DDSFormat *,
                                                                int); // 0x0084BB30
Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *, unsigned,
                                                             Graphics::GraphicsDriver *, const DDSFormat *,
                                                             int); // 0x0084BD50
Graphics::TextureInternal *CreateCompressedTextureFromDDS(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *,
                                                          const DDSFormat *,
                                                          int);                                           // 0x0084BF60
Graphics::TextureInternal *MakeTexture(const DDSFileHeader *, unsigned, Graphics::GraphicsDriver *, int); // 0x0084BFA0
} // namespace TexManager
