// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include "gfx/GFile.h"
#include "gfx/GStd.h"
#include "gfx/GJPEGUtil.h"
#include <string.h>

struct GImageColorMap
{
    UInt StartIndex;
    UInt NumEntries;
    bool HasAlpha;
    struct Entry
    {
        UInt32 R : 8;
        UInt32 G : 8;
        UInt32 B : 8;
        UInt32 A : 8;
    } Entries[256];
};

// FUNCTION: 0x00419270
void GImageBase::SetPixelRGBA(SInt x, SInt y, UInt32 color)
{
    const UInt column = static_cast<UInt>(x);
    const UInt line = static_cast<UInt>(y);
    if (column >= Width || line >= Height)
        return;
    if (Format >= Image_DXT1)
    {
        GASSERT(0);
        return;
    }

    UByte *row = GetScanline(line);
    switch (Format)
    {
    case Image_ARGB_8888: {
        const UInt32 rgba = GByteUtil::LEToSystem(color);
        memcpy(row + column * sizeof(rgba), &rgba, sizeof(rgba));
        break;
    }
    case Image_RGB_888:
        row[column * 3] = static_cast<UByte>(color);
        row[column * 3 + 1] = static_cast<UByte>(color >> 8);
        row[column * 3 + 2] = static_cast<UByte>(color >> 16);
        break;
    case Image_A_8:
        row[column] = static_cast<UByte>(color >> 24);
        break;
    case Image_L_8:
        row[column] = static_cast<UByte>(color);
        break;
    default:
        break;
    }
}

// FUNCTION: 0x00419310
UInt GSTDCALL GImageBase::GetBytesPerPixel(ImageFormat format)
{
    switch (format)
    {
    case Image_L_8:
    case Image_A_8:
    case Image_P_8:
        return 1;
    case Image_ARGB_8888:
        return sizeof(UInt32);
    case Image_RGB_888:
        return 3;
    default:
        return 0;
    }
}

// FUNCTION: 0x004193C0
UInt GImageBase::GetPitch(ImageFormat format, UInt width)
{
    switch (format)
    {
    case Image_A_8:
    case Image_L_8:
    case Image_P_8:
        return width;
    case Image_ARGB_8888:
        return width * sizeof(UInt32);
    case Image_RGB_888:
        return (width * 3 + 3) & ~3u;
    default:
        break;
    }
    return 0;
}

// FUNCTION: 0x00419480
static bool ConvertScanline(const UByte *src, UInt srcBitsPerPixel, GImage::ImageFormat srcFormat, UInt srcSize,
                            UByte *dst, UInt dstBitsPerPixel, GImage::ImageFormat dstFormat, UInt dstSize,
                            GImageColorMap *colorMap)
{
    const UInt srcStride = srcBitsPerPixel / 8;
    const UInt dstStride = dstBitsPerPixel / 8;
    if (srcFormat == GImage::Image_ARGB_8888)
    {
        if (dstFormat == GImage::Image_A_8)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                dst[dstOffset] = src[srcOffset + 3];
            }
            return true;
        }
        else if (dstFormat == GImage::Image_RGB_888)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                dst[dstOffset] = src[srcOffset];
                dst[dstOffset + 1] = src[srcOffset + 1];
                dst[dstOffset + 2] = src[srcOffset + 2];
            }
            return true;
        }
    }
    else if (srcFormat == GImage::Image_RGB_888)
    {
        if (dstFormat == GImage::Image_A_8)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                UByte alpha = static_cast<UByte>((src[srcOffset] + src[srcOffset + 1] + src[srcOffset + 2]) / 3u);
                dst[dstOffset] = alpha;
            }
            return true;
        }
        else if (dstFormat == GImage::Image_ARGB_8888)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                dst[dstOffset] = src[srcOffset];
                dst[dstOffset + 1] = src[srcOffset + 1];
                dst[dstOffset + 2] = src[srcOffset + 2];
                dst[dstOffset + 3] = 0xFF;
            }
            return true;
        }
    }
    else if (srcFormat == GImage::Image_P_8)
    {
        if (dstFormat == GImage::Image_A_8)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                const GImageColorMap::Entry &entry = colorMap->Entries[src[srcOffset]];
                UByte alpha;
                if (colorMap->HasAlpha)
                    alpha = entry.A;
                else
                    alpha = static_cast<UByte>((entry.R + entry.G + entry.B) / 3u);
                dst[dstOffset] = alpha;
            }
            return true;
        }
        else if (dstFormat == GImage::Image_RGB_888 || dstFormat == GImage::Image_ARGB_8888)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                const GImageColorMap::Entry &entry = colorMap->Entries[src[srcOffset]];
                dst[dstOffset] = entry.R;
                dst[dstOffset + 1] = entry.G;
                dst[dstOffset + 2] = entry.B;
                if (dstFormat == GImage::Image_ARGB_8888)
                    dst[dstOffset + 3] = entry.A;
            }
            return true;
        }
    }
    else if (srcFormat == GImage::Image_A_8)
    {
        if (dstFormat == GImage::Image_RGB_888)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                dst[dstOffset] = src[srcOffset];
                dst[dstOffset + 1] = src[srcOffset];
                dst[dstOffset + 2] = src[srcOffset];
            }
            return true;
        }
        else if (dstFormat == GImage::Image_ARGB_8888)
        {
            for (UInt srcOffset = 0, dstOffset = 0; srcOffset < srcSize && dstOffset < dstSize;
                 srcOffset += srcStride, dstOffset += dstStride)
            {
                dst[dstOffset] = 0xFF;
                dst[dstOffset + 1] = 0xFF;
                dst[dstOffset + 2] = 0xFF;
                dst[dstOffset + 3] = src[srcOffset];
            }
            return true;
        }
    }
    return false;
}

GImage *GImage::ConvertImage(ImageFormat destFormat)
{
    const UInt width = Width;
    const UInt height = Height;

    if (Format == destFormat)
    {
        AddRef();
        return this;
    }

    GPtr<GImage> output(GImage::Create(destFormat, width, height), GPtr<GImage>::Adopt);
    GASSERT(output);

    for (UInt y = 0; y < height; y++)
    {
        const UByte *src = GetScanline(y);
        UByte *dst = output->GetScanline(y);

        if (!ConvertScanline(src, GetBytesPerPixel() * 8, Format, GetPitch(), dst, output->GetBytesPerPixel() * 8,
                             destFormat, output->GetPitch(), NULL))
            return 0;
    }

    output->AddRef();
    return output;
}

// FUNCTION: 0x00419730
static const UByte *ParseUInt32(const UByte *cursor, UInt32 *value)
{
    UInt32 raw;
    memcpy(&raw, cursor, sizeof(raw));
    *value = GByteUtil::LEToSystem(raw);
    return cursor + sizeof(raw);
}

struct GImage_DDSFormatDescr
{
    UInt32 RGBBitCount;
    UInt32 RBitMask;
    UInt32 GBitMask;
    UInt32 BBitMask;
    UInt32 ABitMask;
    bool HasAlpha;

    inline GImage_DDSFormatDescr()
    {
        RGBBitCount = RBitMask = GBitMask = BBitMask = ABitMask = 0;
        HasAlpha = false;
    }
};

// FUNCTION: 0x00419740
static bool GImage_ParseDDSHeader(GImageBase *image, const UByte *cursor, const UByte **pixelData,
                                  GImage_DDSFormatDescr *ddsFormat)
{
    enum
    {
        GFx_DDSD_CAPS = 0x00000001l,
        GFx_DDSD_HEIGHT = 0x00000002l,
        GFx_DDSD_WIDTH = 0x00000004l,
        GFx_DDSD_PITCH = 0x00000008l,
        GFx_DDSD_BACKBUFFERCOUNT = 0x00000020l,
        GFx_DDSD_ZBUFFERBITDEPTH = 0x00000040l,
        GFx_DDSD_ALPHABITDEPTH = 0x00000080l,
        GFx_DDSD_LPSURFACE = 0x00000800l,
        GFx_DDSD_PIXELFORMAT = 0x00001000l,
        GFx_DDSD_CKDESTOVERLAY = 0x00002000l,
        GFx_DDSD_CKDESTBLT = 0x00004000l,
        GFx_DDSD_CKSRCOVERLAY = 0x00008000l,
        GFx_DDSD_CKSRCBLT = 0x00010000l,
        GFx_DDSD_MIPMAPCOUNT = 0x00020000l,
        GFx_DDSD_REFRESHRATE = 0x00040000l,
        GFx_DDSD_LINEARSIZE = 0x00080000l,
        GFx_DDSD_TEXTURESTAGE = 0x00100000l,
        GFx_DDSD_FVF = 0x00200000l,
        GFx_DDSD_SRCVBHANDLE = 0x00400000l,
        GFx_DDSD_DEPTH = 0x00800000l
    };
    UInt32 flags;
    UInt32 field;
    cursor = ParseUInt32(cursor, &flags);

    cursor = ParseUInt32(cursor, &field);
    if (flags & GFx_DDSD_HEIGHT)
        image->Height = field;

    cursor = ParseUInt32(cursor, &field);
    if (flags & GFx_DDSD_WIDTH)
        image->Width = field;
    cursor = ParseUInt32(cursor, &field);
    if (flags & GFx_DDSD_PITCH)
        image->Pitch = field;

    cursor = ParseUInt32(cursor, &field);

    cursor = ParseUInt32(cursor, &field);
    if (flags & GFx_DDSD_MIPMAPCOUNT)
        image->MipMapCount = field;

    cursor += 11 * sizeof(UInt32); // reserved header words

    if (flags & GFx_DDSD_PIXELFORMAT)
    {
        cursor = ParseUInt32(cursor, &field);
        if (field != 8 * sizeof(UInt32))
        {
            GASSERT(0);
            return false;
        }
        enum GFx_DDPIXELFORMAT
        {
            GFx_DDPF_ALPHAPIXELS = 0x00000001l,
            GFx_DDPF_ALPHA = 0x00000002l,
            GFx_DDPF_FOURCC = 0x00000004l,
            GFx_DDPF_PALETTEINDEXED4 = 0x00000008l,
            GFx_DDPF_PALETTEINDEXEDTO8 = 0x00000010l,
            GFx_DDPF_PALETTEINDEXED8 = 0x00000020l,
            GFx_DDPF_RGB = 0x00000040l,
            GFx_DDPF_COMPRESSED = 0x00000080l
        };
        UInt32 pixelFlags;
        cursor = ParseUInt32(cursor, &pixelFlags);
        cursor = ParseUInt32(cursor, &field);
        if (pixelFlags & GFx_DDPF_FOURCC)
        {
            if (field == 0x35545844) // DXT5
                image->Format = GImage::Image_DXT5;
            else if (field == 0x33545844) // DXT3
                image->Format = GImage::Image_DXT3;
            else if (field == 0x31545844) // DXT1
                image->Format = GImage::Image_DXT1;
            cursor += 5 * sizeof(UInt32); // RGB bit count and four channel masks
        }
        else if ((pixelFlags & GFx_DDPF_RGB) || (pixelFlags & GFx_DDPF_ALPHA))
        {
            UInt32 bitCount;
            cursor = ParseUInt32(cursor, &bitCount);
            if (ddsFormat)
                ddsFormat->RGBBitCount = bitCount;
            switch (bitCount)
            {
            case 32:
                image->Format = GImage::Image_ARGB_8888;
                break;
            case 24:
                image->Format = GImage::Image_RGB_888;
                break;
            case 8:
                if (pixelFlags & GFx_DDPF_ALPHA)
                {
                    image->Format = GImage::Image_A_8;
                    break;
                }
            default:
                GASSERT(0);
            }
            if (!(flags & GFx_DDSD_PITCH))
                image->Pitch = image->Width * (bitCount / 8);

            cursor = ParseUInt32(cursor, &field);
            if (ddsFormat)
                ddsFormat->RBitMask = field;
            cursor = ParseUInt32(cursor, &field);
            if (ddsFormat)
                ddsFormat->GBitMask = field;
            cursor = ParseUInt32(cursor, &field);
            if (ddsFormat)
                ddsFormat->BBitMask = field;
            cursor = ParseUInt32(cursor, &field);
            if (ddsFormat && (pixelFlags & GFx_DDPF_ALPHAPIXELS))
            {
                ddsFormat->ABitMask = field;
                ddsFormat->HasAlpha = true;
            }

            if (field == 0 && bitCount == 32)
            {
                GASSERT(0);
            }
        }
        GASSERT(image->Format != GImage::Image_None);
        if (image->Format == GImage::Image_None)
            return false;
    }
    else
        cursor += 8 * sizeof(UInt32); // pixel format
    cursor += 5 * sizeof(UInt32);     // capabilities and the reserved word
    if (pixelData)
        *pixelData = cursor;
    return true;
}

// FUNCTION: 0x00419920
UByte GFASTCALL GFx_CalcShiftByMask(UInt32 mask)
{
    UInt shift = 0;

    if (mask == 0)
        return 0;

    if ((mask & 0xFFFFFFu) == 0)
    {
        mask >>= 24;
        shift += 24;
    }
    else if ((mask & 0xFFFFu) == 0)
    {
        mask >>= 16;
        shift += 16;
    }
    else if ((mask & 0xFFu) == 0)
    {
        mask >>= 8;
        shift += 8;
    }
    while ((mask & 1) == 0)
    {
        mask >>= 1;
        ++shift;
    }
    return static_cast<UByte>(shift);
}

// Computes the byte size of a mipmap level for the given image format and
// dimensions.
// FUNCTION: 0x00419970
UInt GImageBase::GetMipMapLevelSize(ImageFormat format, UInt width, UInt height)
{
    UInt levelSize;
    if (format == Image_DXT1)
        levelSize = GTL::gmax(1u, (width + 3) / 4) * GTL::gmax(1u, (height + 3) / 4) * 8;
    else if (format >= Image_DXT3 && format <= Image_DXT5)
        levelSize = GTL::gmax(1u, (width + 3) / 4) * GTL::gmax(1u, (height + 3) / 4) * 16;
    else
        levelSize = GetPitch(format, width) * height;
    return levelSize;
}

// FUNCTION: 0x00419A00
UByte *GImageBase::GetMipLevelData(UInt level, UInt *outWidth, UInt *outHeight, UInt *outPitch)
{
    if (level > MipMapCount)
        return 0;
    if (level == 0)
    {
        if (outWidth)
            *outWidth = Width;
        if (outHeight)
            *outHeight = Height;
        if (outPitch)
            *outPitch = Pitch;
        return pData;
    }

    UInt32 width = Width;
    UInt32 height = Height;
    UByte *levelData = pData;
    for (UInt i = 0; i < level; ++i)
    {
        levelData += GetMipMapLevelSize(Format, width, height);
        width = GTL::gmax(UInt32(1), width / 2);
        height = GTL::gmax(UInt32(1), height / 2);
    }
    if (outWidth)
        *outWidth = width;
    if (outHeight)
        *outHeight = height;
    if (outPitch)
        *outPitch = GetPitch(Format, width);
    GASSERT(levelData < (pData + DataSize));
    return levelData < pData + DataSize ? levelData : 0;
}

// FUNCTION: 0x00419AD0
bool PostProcessUDDSData(GImage *image, const GImage_DDSFormatDescr &ddsFormat)
{
    if (!image->IsDataCompressed() &&
        (image->Format == GImage::Image_ARGB_8888 || image->Format == GImage::Image_RGB_888))
    {
        const UByte redShift = GFx_CalcShiftByMask(ddsFormat.RBitMask);
        const UByte greenShift = GFx_CalcShiftByMask(ddsFormat.GBitMask);
        const UByte blueShift = GFx_CalcShiftByMask(ddsFormat.BBitMask);
        const UByte alphaShift = GFx_CalcShiftByMask(ddsFormat.ABitMask);

        for (UInt level = 0; level < image->MipMapCount; ++level)
        {
            UInt width, height;
            UInt pitch;
            UByte *levelData = image->GetMipLevelData(level, &width, &height, &pitch);
            GASSERT(levelData);
            if (!levelData)
                return false;
            for (UInt y = 0; y < height; y++)
            {
                UByte *row = levelData + pitch * y;
                if (image->Format == GImage::Image_RGB_888)
                {
                    for (UInt offset = 0, rowBytes = width * 3; offset < rowBytes; offset += 3)
                    {
                        const UInt32 pixel = row[offset] | (static_cast<UInt32>(row[offset + 1]) << 8) |
                                             (static_cast<UInt32>(row[offset + 2]) << 16);
                        row[offset + 2] = static_cast<UByte>(pixel >> blueShift);
                        row[offset + 1] = static_cast<UByte>(pixel >> greenShift);
                        row[offset] = static_cast<UByte>(pixel >> redShift);
                    }
                }
                else if (image->Format == GImage::Image_ARGB_8888)
                {
                    for (UInt offset = 0, rowBytes = width * 4; offset < rowBytes; offset += 4)
                    {
                        const UInt32 pixel = row[offset] | (static_cast<UInt32>(row[offset + 1]) << 8) |
                                             (static_cast<UInt32>(row[offset + 2]) << 16) |
                                             (static_cast<UInt32>(row[offset + 3]) << 24);
                        row[offset + 2] = static_cast<UByte>(pixel >> blueShift);
                        row[offset + 1] = static_cast<UByte>(pixel >> greenShift);
                        row[offset] = static_cast<UByte>(pixel >> redShift);
                        if (ddsFormat.HasAlpha)
                            row[offset + 3] = static_cast<UByte>(pixel >> alphaShift);
                        else
                            row[offset + 3] = 0xFF;
                    }
                }
            }
        }
    }
    return true;
}

// Copies the elements of another array of 4-byte values into this one (resizing first).
// FUNCTION: 0x00419CC0 std::garray<GColor>::operator=

// FUNCTION: 0x00419CF0 GImageBase::ClearImageBase

// FUNCTION: 0x00419D50
GImageBase::GImageBase(const GImageBase &src)
{
    if (src.pData)
    {
        pData = static_cast<UByte *>(GMemory::Alloc(src.DataSize));
        if (pData)
        {
            DataSize = src.DataSize;
            Format = src.Format;
            Width = src.Width;
            Height = src.Height;
            Pitch = src.Pitch;
            MipMapCount = src.MipMapCount;
            ColorMap = src.ColorMap;
            memcpy(pData, src.pData, src.DataSize);
            return;
        }
    }
    Format = Image_None;
    Pitch = 0;
    Height = 0;
    Width = 0;
    pData = 0;
    DataSize = 0;
    MipMapCount = 1;
    ColorMap.clear();
}

// From src/ThirdParty_Scaleform/0x00419F20_GImage_Create.cpp
// FUNCTION: 0x00419F20
GImage *__stdcall GImage::Create(ImageFormat format, UInt32 width, UInt32 height)
{
    GImage *image = new GImage(format, width, height);
    if (!image->pData || !width || !height)
    {
        image->Release();
        return 0;
    }
    return image;
}

// FUNCTION: 0x00419F80
GImage *__stdcall GImage::ReadTga(GFile *in, ImageFormat destFormat)
{
    if (!in || !in->IsValid())
        return 0;

    UByte idLen = in->ReadUByte();
    UByte colorMapType = in->ReadUByte();
    UByte imageType = in->ReadUByte();

    GImageColorMap colorMap;
    colorMap.StartIndex = in->ReadUInt16();
    colorMap.NumEntries = in->ReadUInt16();
    UInt colorMapEntrySize = in->ReadUByte();
    if (colorMapEntrySize > 0 && colorMapEntrySize != 24 && colorMapEntrySize != 32)
        return 0;

    in->ReadUInt16();
    in->ReadUInt16();
    UInt16 width = in->ReadUInt16();
    UInt16 height = in->ReadUInt16();
    UByte bitsPerPixel = in->ReadUByte();
    UByte imageDescriptor = in->ReadUByte();

    if (!((colorMapType == 0 && imageType == 2) || (colorMapType == 1 && imageType == 1)))
        return 0;

    if (idLen > 0)
        in->SkipBytes(idLen);

    ImageFormat srcFormat;
    SInt srcScanlineSize, dstScanlineSize;
    switch (bitsPerPixel)
    {
    case 8:
        srcFormat = Image_P_8;
        srcScanlineSize = width;
        break;
    case 24:
        srcFormat = Image_RGB_888;
        srcScanlineSize = width * 3;
        break;
    case 32:
        srcFormat = Image_ARGB_8888;
        srcScanlineSize = width * 4;
        break;
    default:
        return 0;
    }

    UByte dstBitsPerPixel = bitsPerPixel;
    if (destFormat == Image_None)
    {
        if (srcFormat == Image_P_8)
        {
            if (colorMapEntrySize < 32)
            {
                destFormat = Image_RGB_888;
                dstScanlineSize = width * 3;
                dstBitsPerPixel = 24;
            }
            else
            {
                destFormat = Image_ARGB_8888;
                dstScanlineSize = width * 4;
                dstBitsPerPixel = 32;
            }
        }
        else
        {
            destFormat = srcFormat;
            dstScanlineSize = srcScanlineSize;
        }
    }
    else
    {
        switch (destFormat)
        {
        case Image_A_8:
            dstBitsPerPixel = 8;
            dstScanlineSize = width;
            break;
        case Image_P_8:
            dstBitsPerPixel = 8;
            dstScanlineSize = width;
            break;
        case Image_RGB_888:
            dstBitsPerPixel = 24;
            dstScanlineSize = width * 3;
            break;
        case Image_ARGB_8888:
            dstBitsPerPixel = 32;
            dstScanlineSize = width * 4;
            break;
        default:
            return 0;
        }
    }

    if (colorMapType == 1 && imageType == 1)
    {
        UInt entryBytes = (colorMapEntrySize + 7) / 8;
        if (entryBytes * colorMap.NumEntries > sizeof(colorMap.Entries))
            return 0;
        if (colorMapEntrySize == 32)
            colorMap.HasAlpha = true;
        else
            colorMap.HasAlpha = false;
        for (UInt i = 0; i < colorMap.NumEntries; ++i)
        {
            colorMap.Entries[i].R = in->ReadUByte();
            colorMap.Entries[i].G = in->ReadUByte();
            colorMap.Entries[i].B = in->ReadUByte();
            if (colorMapEntrySize == 32)
                colorMap.Entries[i].A = in->ReadUByte();
            else
                colorMap.Entries[i].A = 0xFF;
        }
    }

    GPtr<GImage> image(GImage::Create(destFormat, width, height), GPtr<GImage>::Adopt);
    if (image)
    {
        UByte *srcRow = 0;
        UByte rowBuffer[16384];
        if (static_cast<UInt>(srcScanlineSize) > sizeof(rowBuffer))
            srcRow = static_cast<UByte *>(GALLOC(srcScanlineSize));
        else
            srcRow = rowBuffer;

        int dstY = (imageDescriptor & 0x20) ? 0 : height - 1;
        UInt y;
        for (y = 0; y < height; y++)
        {
            UByte *dstRow = image->GetScanline(GTL::gabs(dstY));
            UByte *row;
            if (srcFormat == destFormat)
                row = dstRow;
            else
                row = srcRow;
            if (in->Read(row, srcScanlineSize) != srcScanlineSize)
                break;

            if (srcFormat == Image_ARGB_8888)
            {
                for (UInt x = 0, end = width * 4; x < end; x += 4)
                {
                    UByte blue = row[x];
                    row[x] = row[x + 2];
                    row[x + 2] = blue;
                }
            }
            else if (srcFormat == Image_RGB_888)
            {
                for (UInt x = 0, end = width * 3; x < end; x += 3)
                {
                    UByte blue = row[x];
                    row[x] = row[x + 2];
                    row[x + 2] = blue;
                }
            }
            else if (destFormat == Image_P_8)
            {
                image->ColorMap.resize(colorMap.NumEntries);
                for (UInt i = 0; i < colorMap.NumEntries; ++i)
                    image->ColorMap[i].SetRGBA(colorMap.Entries[i].R, colorMap.Entries[i].G, colorMap.Entries[i].B,
                                               colorMap.Entries[i].A);
            }
            if (srcFormat != destFormat)
            {
                if (!ConvertScanline(srcRow, bitsPerPixel, srcFormat, srcScanlineSize, dstRow, dstBitsPerPixel,
                                     destFormat, dstScanlineSize, &colorMap))
                    break;
            }
            --dstY;
        }
        if (srcRow && srcRow != rowBuffer)
            GFREE(srcRow);
        if (y < height)
            return 0;
    }
    image->AddRef();
    return image;
}

// FUNCTION: 0x0041A5B0
GImage *GSTDCALL GImage::ReadJpeg(GFile *in)
{
    GJPEGInput *jpeg = GJPEGInput::Create(in);
    if (!jpeg)
        return 0;
    GImage *image;
    if (!jpeg->IsErrorOccurred())
    {
        image = Create(Image_RGB_888, jpeg->GetWidth(), jpeg->GetHeight());
        if (image)
        {
            for (UInt y = 0; y < image->Height; y++)
            {
                if (!jpeg->ReadScanline(image->GetScanline(y)))
                {
                    image->Release();
                    image = 0;
                    break;
                }
            }
        }
    }
    else
    {
        image = 0;
    }
    delete jpeg;
    return image;
}

// FUNCTION: 0x0041A660
GImage *GImage::ReadDDS(GFile *in)
{
    if (!in->IsValid())
        return 0;

    GImageBase header;
    const SInt fileSize = in->GetLength();
    const UInt32 signature = in->ReadUInt32();
    if (signature != 0x20534444) // "DDS "
        return 0;

    const UInt32 headerSize = in->ReadUInt32();
    if (headerSize != 124)
        return 0;
    UByte buffer[256];
    const SInt remaining = headerSize - sizeof(headerSize);
    if (in->Read(buffer, remaining) != remaining)
        return 0;

    header.ClearImageBase();
    GImage_DDSFormatDescr ddsFormat;
    if (!GImage_ParseDDSHeader(&header, buffer, 0, &ddsFormat))
        return 0;

    GImage *image = new GImage();
    if (!image)
        return 0;
    image->Format = header.Format;
    image->Height = header.Height;
    image->Width = header.Width;
    image->Pitch = header.Pitch;
    image->MipMapCount = header.MipMapCount;

    const SInt dataSize = fileSize - in->Tell();
    UByte *data = static_cast<UByte *>(GALLOC(dataSize));
    if (!data)
    {
        image->Release();
        return 0;
    }

    if (in->Read(data, dataSize) != dataSize)
    {
        image->Release();
        GFREE(data);
        return 0;
    }

    image->pData = data;
    image->DataSize = dataSize;

    if (!PostProcessUDDSData(image, ddsFormat))
    {
        image->Release();
        return 0;
    }

    return image;
}

// From src/ThirdParty_Scaleform/0x00419E20_GImage_GImage.cpp
// FUNCTION: 0x00419E20
GImage::GImage()
{
    Format = Image_None;
    Pitch = 0;
    Height = 0;
    Width = 0;
    pData = 0;
    DataSize = 0;
    MipMapCount = 1;
}

// From src/ThirdParty_Scaleform/0x00419E60_GImage_GImage.cpp
// FUNCTION: 0x00419E60
GImage::GImage(ImageFormat format, UInt32 width, UInt32 height)
{
    Pitch = GetPitch(format, width);
    DataSize = GetMipMapLevelSize(format, width, height);
    pData = static_cast<UByte *>(GMemory::Alloc(DataSize));
    if (pData)
    {
        Format = format;
        Width = width;
        Height = height;
        memset(pData, 0, DataSize);
    }
    else
        ClearImageBase();
    MipMapCount = 1;
}

// From src/ThirdParty_Scaleform/0x00419EF0_GImage_GImage.cpp
// FUNCTION: 0x00419EF0
GImage::~GImage()
{
    if (pData)
        GMemory::Free(pData);
}
