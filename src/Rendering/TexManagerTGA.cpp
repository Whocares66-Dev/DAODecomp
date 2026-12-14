#include "PCH/GraphicsPCH.h"
#include "Graphics/Format.h"
#include "Graphics/ResourcePool.h"
#include "TexManager.h"
#include "Graphics/ResourceUsage.h"
#include "TexManager/FillTGADataOp.h"

namespace TexManager
{
// FUNCTION: 0x0084C010
bool __cdecl TGA::IsRLETrueColor(const TGAHdr *header)
{
    unsigned char signature[12] = {0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (memcmp(signature, header, sizeof(signature)) == 0)
        return true;
    return false;
}

static inline unsigned ImageSize(const TGAHdr *header, unsigned bytesPerPixel)
{
    unsigned height = header->height;
    return height * header->width * bytesPerPixel;
}

static inline unsigned char *AllocatePixels(unsigned size)
{
    return static_cast<unsigned char *>(::operator new(size));
}

// FUNCTION: 0x0084C0F0
void *__cdecl TGA::DecodeUncompressed(const unsigned char *pixels, const TGAHdr *header, const TGAFmt *format)
{
    unsigned size = ImageSize(header, format->dstBpp);
    unsigned pad = format->dstBpp - format->srcBpp;
    bool flip = (header->desc & 0x20) == 0;
    unsigned char *decoded = AllocatePixels(size);
    if (pad == 0 && !flip)
    {
        memcpy(decoded, pixels, ImageSize(header, format->srcBpp));
        return decoded;
    }
    unsigned char *output = decoded;
    unsigned srcBpp = format->srcBpp;
    unsigned dstBpp = format->dstBpp;
    unsigned width = header->width;
    unsigned height = header->height;
    for (unsigned row = 0; row < height; ++row)
    {
        unsigned sourceRow = flip ? (height - row - 1) : row;
        const unsigned char *source = pixels + width * sourceRow * srcBpp;
        for (unsigned col = 0; col < header->width; ++col)
        {
            memcpy(output, source, srcBpp);
            if (pad > 0)
            {
                memset(output + srcBpp, 0xff, pad);
            }
            output += dstBpp;
            source += srcBpp;
        }
    }
    return decoded;
}

// FUNCTION: 0x0084C220
void *__cdecl TGA::DecodeRLE(const unsigned char *pixels, const TGAHdr *header, const TGAFmt *format)
{
    unsigned size = ImageSize(header, format->dstBpp);
    unsigned pad = format->dstBpp - format->srcBpp;
    unsigned char *decoded = AllocatePixels(size);
    unsigned outOffset = 0;
    if (decoded)
    {
        unsigned inOffset = 0;
        unsigned char *pixel = AllocatePixels(format->srcBpp);
        do
        {
            // The high bit identifies a run packet. The low seven bits store the pixel count minus one.
            unsigned char count = pixels[inOffset++];
            if (count < 0x80)
            {
                ++count;
                if (format->dstBpp * count + outOffset > size)
                {
                    operator delete(pixel);
                    operator delete(decoded);
                    return 0;
                }
                if (pad == 0)
                {
                    memcpy(decoded + outOffset, pixels + inOffset, format->srcBpp * count);
                    outOffset += format->srcBpp * count;
                    inOffset += format->srcBpp * count;
                }
                else
                {
                    for (unsigned short i = 0; i < count; ++i)
                    {
                        memcpy(decoded + outOffset, pixels + inOffset, format->srcBpp);
                        memset(decoded + format->srcBpp + outOffset, 0xff, pad);
                        outOffset += format->dstBpp;
                        inOffset += format->srcBpp;
                    }
                }
            }
            else
            {
                // Byte wrap clears the run flag and converts the stored length to a count.
                count += 0x81;
                if (count * format->dstBpp + outOffset > size)
                {
                    operator delete(pixel);
                    operator delete(decoded);
                    return 0;
                }
                memcpy(pixel, pixels + inOffset, format->srcBpp);
                inOffset += format->srcBpp;
                if (format->srcBpp == 3)
                {
                    for (unsigned short i = 0; i < count; ++i)
                    {
                        decoded[outOffset] = pixel[0];
                        decoded[outOffset + 1] = pixel[1];
                        decoded[outOffset + 2] = pixel[2];
                        decoded[outOffset + 3] = 0xff;
                        outOffset += 4;
                    }
                }
                else
                {
                    for (unsigned short i = 0; i < count; ++i)
                    {
                        decoded[outOffset] = pixel[0];
                        decoded[outOffset + 1] = pixel[1];
                        decoded[outOffset + 2] = pixel[2];
                        decoded[outOffset + 3] = pixel[3];
                        outOffset += 4;
                    }
                }
            }
        } while (outOffset < size);
        operator delete(pixel);
        return decoded;
    }
    return 0;
}

// FUNCTION: 0x0084C430
bool __cdecl TGA::Is24BitTrueColor(const TGAHdr *header)
{
    if ((IsRLETrueColor(header) || header->imageType == 2) && header->bpp == 24)
        return true;
    return false;
}

// FUNCTION: 0x0084C460
bool __cdecl TGA::Is32BitTrueColor(const TGAHdr *header)
{
    if ((IsRLETrueColor(header) || header->imageType == 2) && header->bpp == 32)
        return true;
    return false;
}

// The two records at 0x00B2B4AC and 0x00B2B4C0 are selected by the source pixel depth.
static const TGAFmt s_formatInfo[] = {{3, 4, Graphics::FormatX8R8G8B8, 0, 0}, {4, 4, Graphics::FormatA8R8G8B8, 0, 0}};

// FUNCTION: 0x0084C490
const TGAFmt *__cdecl TGA::GetFormatInfo(const TGAHdr *header)
{
    if (Is24BitTrueColor(header))
        return &s_formatInfo[0];
    return Is32BitTrueColor(header) ? &s_formatInfo[1] : 0;
}
} // namespace TexManager

// FUNCTION: 0x0084C4C0
bool TexManager::FillTGADataOp::Execute()
{
    const unsigned char *pixels = static_cast<const unsigned char *>(fileData) + sizeof(TGAHdr);
    void *decoded;
    if (TGA::IsRLETrueColor(header))
    {
        decoded = TGA::DecodeRLE(pixels, header, format);
    }
    else
    {
        decoded = TGA::DecodeUncompressed(pixels, header, format);
    }
    if (decoded == 0)
    {
        return false;
    }
    Graphics::LockedRect locked;
    RECT rect;
    rect.bottom = header->height;
    rect.top = 0;
    rect.left = 0;
    rect.right = header->width;
    texture->LockLevel(0, &rect, &locked, 0);
    unsigned size = ImageSize(header, format->dstBpp);
    memcpy(locked.pBits, decoded, size);
    texture->UnlockLevel(0);
    operator delete(decoded);
    return true;
}

// FUNCTION: 0x0084C590
Graphics::Texture2D *TexManager::CreateTextureFromTGA(const void *tgaHeader, Graphics::GraphicsDriver *device)
{
    const TGAHdr *hdr = static_cast<const TGAHdr *>(tgaHeader);
    const TGAFmt *info = TGA::GetFormatInfo(hdr);
    if (info == 0)
    {
        return 0;
    }
    Graphics::Texture2D *tex = device->CreateTexture2D(hdr->width, hdr->height, 0, Graphics::UsageGenerateMipmaps,
                                                       info->format, Graphics::PoolManaged);
    FillTGADataOp op;
    op.texture = tex;
    op.fileData = tgaHeader;
    op.header = hdr;
    op.format = info;
    op.Execute();
    return tex;
}
