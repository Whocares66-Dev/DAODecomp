// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include "gfx/GFile.h"
#include "gfx/GStd.h"
#include <string.h>

struct GImageColorMap
{
    UInt StartIndex;
    UInt NumEntries;
    bool HasAlpha;
    struct Entry
    {
        UInt32 R: 8;
        UInt32 G: 8;
        UInt32 B: 8;
        UInt32 A: 8;
    } Entries[256];
};

static bool ConvertScanline(const UByte* srcScanlineArg, UInt srcBitsPerPixelArg, GImage::ImageFormat srcFormatArg, UInt srcScanlineSizeArg,
    UByte* dstScanlineArg, UInt dstBitsPerPixelArg, GImage::ImageFormat dstFormatArg, UInt dstScanlineSizeArg,
    void* extraInfoArg)
{
    GUNUSED(extraInfoArg);

    UInt srcDeltaVar = srcBitsPerPixelArg / 8;
    UInt dstDeltaVar = dstBitsPerPixelArg / 8;
    if (srcFormatArg == GImage::Image_ARGB_8888)
    {
        if (dstFormatArg == GImage::Image_A_8)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                dstScanlineArg[jVar] = srcScanlineArg[iVar+3];
            }
            return true;
        }
        else if (dstFormatArg == GImage::Image_RGB_888)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                dstScanlineArg[jVar] = srcScanlineArg[iVar];
                dstScanlineArg[jVar+1] = srcScanlineArg[iVar+1];
                dstScanlineArg[jVar+2] = srcScanlineArg[iVar+2];
            }
            return true;
        }
    }
    else if (srcFormatArg == GImage::Image_RGB_888)
    {
        if (dstFormatArg == GImage::Image_A_8)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                UByte alphaVar = UByte((UInt(srcScanlineArg[iVar]) + srcScanlineArg[iVar+1] + srcScanlineArg[iVar+2])/3);
                dstScanlineArg[jVar] = alphaVar;
            }
            return true;
        }
        else if (dstFormatArg == GImage::Image_ARGB_8888)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                dstScanlineArg[jVar] = srcScanlineArg[iVar];
                dstScanlineArg[jVar+1] = srcScanlineArg[iVar+1];
                dstScanlineArg[jVar+2] = srcScanlineArg[iVar+2];
                dstScanlineArg[jVar+3] = 0xFF;
            }
            return true;
        }
    }
    else if (srcFormatArg == GImage::Image_P_8)
    {
        const GImageColorMap* colorMapVar = reinterpret_cast<GImageColorMap*>(extraInfoArg);
        if (dstFormatArg == GImage::Image_A_8)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                const GImageColorMap::Entry& cmEntryVar = colorMapVar->Entries[srcScanlineArg[iVar]];
                UByte alphaVar;
                if (colorMapVar->HasAlpha)
                    alphaVar = cmEntryVar.A;
                else
                    alphaVar = UByte((UInt(cmEntryVar.R) + cmEntryVar.G + cmEntryVar.B)/3);
                dstScanlineArg[jVar] = alphaVar;
            }
            return true;
        }
        else if (dstFormatArg == GImage::Image_RGB_888 || dstFormatArg == GImage::Image_ARGB_8888)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                const GImageColorMap::Entry& cmEntryVar = colorMapVar->Entries[srcScanlineArg[iVar]];
                dstScanlineArg[jVar] = cmEntryVar.R;
                dstScanlineArg[jVar+1] = cmEntryVar.G;
                dstScanlineArg[jVar+2] = cmEntryVar.B;
                if (dstFormatArg == GImage::Image_ARGB_8888)
                    dstScanlineArg[jVar+3] = cmEntryVar.A;
            }
            return true;
        }
    }
    else if (srcFormatArg == GImage::Image_A_8)
    {
        if (dstFormatArg == GImage::Image_RGB_888)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                dstScanlineArg[jVar] = srcScanlineArg[iVar];
                dstScanlineArg[jVar+1] = srcScanlineArg[iVar];
                dstScanlineArg[jVar+2] = srcScanlineArg[iVar];
            }
            return true;
        }
        else if (dstFormatArg == GImage::Image_ARGB_8888)
        {
            for(UInt iVar = 0, jVar = 0; iVar < srcScanlineSizeArg && jVar < dstScanlineSizeArg; iVar += srcDeltaVar, jVar += dstDeltaVar)
            {
                dstScanlineArg[jVar] = 0xFF;
                dstScanlineArg[jVar+1] = 0xFF;
                dstScanlineArg[jVar+2] = 0xFF;
                dstScanlineArg[jVar+3] = srcScanlineArg[iVar];
            }
            return true;
        }
    }
    return false;
}

GImage* __stdcall GImage::Create(ImageFormat format, UInt32 width, UInt32 height)
{
    GImage* p = new GImage(format, width, height);
    if (!p->pData || !width || !height) {
        p->Release();
        p = 0;
    }
    return p;
}

// FUNCTION: 0x00419F80
GImage* __stdcall GImage::ReadTga(GFile* in, ImageFormat destFormat)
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

    GPtr<GImage> pimage = *GImage::Create(destFormat, width, height);
    if (pimage)
    {
        UByte* pscanline = 0;
        UByte scanlineBuf[16384];
        if (UInt(srcScanlineSize) > sizeof(scanlineBuf))
            pscanline = (UByte*)GALLOC(srcScanlineSize);
        else
            pscanline = scanlineBuf;

        int dstY = (imageDescriptor & 0x20) ? 0 : height - 1;
        UInt y;
        for (y = 0; y < height; y++)
        {
            UByte* pdstScanline = pimage->GetScanline(GTL::gabs(dstY));
            UByte* pbuf;
            if (srcFormat == destFormat)
                pbuf = pdstScanline;
            else
                pbuf = pscanline;
            if (in->Read(pbuf, srcScanlineSize) != srcScanlineSize)
                break;

            if (srcFormat == Image_ARGB_8888)
            {
                for (UInt x = 0, end = width * 4; x < end; x += 4)
                {
                    UByte tmp = pbuf[x];
                    pbuf[x] = pbuf[x + 2];
                    pbuf[x + 2] = tmp;
                }
            }
            else if (srcFormat == Image_RGB_888)
            {
                for (UInt x = 0, end = width * 3; x < end; x += 3)
                {
                    UByte tmp = pbuf[x];
                    pbuf[x] = pbuf[x + 2];
                    pbuf[x + 2] = tmp;
                }
            }
            else if (destFormat == Image_P_8)
            {
                pimage->ColorMap.resize(colorMap.NumEntries);
                for (UInt i = 0; i < colorMap.NumEntries; ++i)
                    pimage->ColorMap[i].SetRGBA(colorMap.Entries[i].R, colorMap.Entries[i].G, colorMap.Entries[i].B, colorMap.Entries[i].A);
            }
            if (srcFormat != destFormat)
            {
                if (!ConvertScanline(pscanline, bitsPerPixel, srcFormat, srcScanlineSize,
                    pdstScanline, dstBitsPerPixel, destFormat, dstScanlineSize, &colorMap))
                    break;
            }
            --dstY;
        }
        if (pscanline && pscanline != scanlineBuf)
            GFREE(pscanline);
        if (y < height)
            return 0;
    }
    pimage->AddRef();
    return pimage;
}
