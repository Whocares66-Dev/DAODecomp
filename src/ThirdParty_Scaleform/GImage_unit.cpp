// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include "gfx/GJPEGUtil.h"
#include "gfx/GFile.h"
#include "gfx/GStd.h"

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

GImageBase::GImageBase(const GImageBase &srcArg)
{

    if (srcArg.pData && (pData = (UByte*)GALLOC(srcArg.DataSize)) != 0)
    {
        DataSize= srcArg.DataSize;
        Format = srcArg.Format;
        Width = srcArg.Width;
        Height = srcArg.Height;
        Pitch = srcArg.Pitch;
        MipMapCount = srcArg.MipMapCount;
        ColorMap = srcArg.ColorMap;
        memcpy(pData, srcArg.pData, srcArg.DataSize);
    }
    else
    {
        Format = Image_None;
        Width =
        Height =
        Pitch = 0;
        pData = 0;
        DataSize= 0;
        MipMapCount = 1;
        ColorMap.clear();
    }
}

// FUNCTION: 0x00419270
void GImageBase::SetPixelRGBA(SInt xArg, SInt yArg, UInt32 colorArg)
{

    if ( (((UInt)xArg) >= Width) || (((UInt)yArg) >= Height))
    return;
    if (Format >= Image_DXT1)
    {
        GASSERT(0);
        return;
    }

    UByte *lineVar = GetScanline(yArg);

    switch(Format)
    {
        case Image_ARGB_8888:
        *(((UInt32*)lineVar) + xArg) = GByteUtil::LEToSystem(colorArg);
        break;
        case Image_RGB_888:

        *(lineVar + xArg * 3) = (UByte) colorArg & 0xFF;
        *(lineVar + xArg * 3 + 1) = (UByte) (colorArg>>8) & 0xFF;
        *(lineVar + xArg * 3 + 2) = (UByte) (colorArg>>16) & 0xFF;
        break;
        case Image_A_8:
        *(lineVar + xArg) = (UByte) (colorArg >> 24);
        break;
        case Image_L_8:
        *(lineVar + xArg) = (UByte) colorArg & 0xFF;
        break;
        default:
        break;
    }
}

void GImageBase::SetPixelAlpha(SInt xArg, SInt yArg, UByte alphaArg)
{
    if ( (((UInt)xArg) >= Width) || (((UInt)yArg) >= Height))
    return;
    if (Format >= Image_DXT1)
    {
        GASSERT(0);
        return;
    }

    UByte *lineVar = GetScanline(yArg);

    switch(Format)
    {
        case Image_ARGB_8888:

        *(lineVar + xArg * 4 + 3) = alphaArg;
        break;
        case Image_A_8:
        *(lineVar + xArg) = alphaArg;
        break;
        default:
        break;
    }
}

void GImageBase::SetPixelLum(SInt xArg, SInt yArg, UByte lumArg)
{
    if ( (((UInt)xArg) >= Width) || (((UInt)yArg) >= Height))
    return;
    if (Format >= Image_DXT1)
    {
        GASSERT(0);
        return;
    }

    UByte *lineVar = GetScanline(yArg);

    switch(Format)
    {
        case Image_ARGB_8888:
        *(lineVar + xArg * 4) = lumArg;
        *(lineVar + xArg * 4 + 1) = lumArg;
        *(lineVar + xArg * 4 + 2) = lumArg;
        break;
        case Image_RGB_888:
        *(lineVar + xArg * 3) = lumArg;
        *(lineVar + xArg * 3 + 1) = lumArg;
        *(lineVar + xArg * 3 + 2) = lumArg;
        break;
        case Image_L_8:
        *(lineVar + xArg) = lumArg;
        break;
        default:
        break;
    }
}

UInt GImageBase::GetBytesPerPixel(GImageBase::ImageFormat fmtArg)
{
    switch(fmtArg)
    {
        case Image_A_8:
        case Image_L_8:
        case Image_P_8:
        return 1;
        case Image_ARGB_8888:
        return 4;
        case Image_RGB_888:
        return 3;
        default:
        break;
    }
    return 0;
}

// FUNCTION: 0x004193C0
UInt GImageBase::GetPitch(ImageFormat fmtArg, UInt widthArg)
{
    switch(fmtArg)
    {
        case Image_A_8:
        case Image_L_8:
        case Image_P_8:
        return widthArg;
        case Image_ARGB_8888:
        return widthArg * 4;
        case Image_RGB_888:
        return (widthArg * 3 + 3) & ~3;
        default:
        break;
    }
    return 0;
}

GINLINE size_t GImageBase_BernsteinHash(const void* pdataIn, size_t size, size_t seed = 5381)
{
    const UByte* pdata = (const UByte*) pdataIn;
    UPInt h = seed;

    while (size > 0)
    {
        size--;
        h = ((h << 5) + h) ^ (UInt) pdata[size];
    }

    return h;
}

UPInt GImageBase::ComputeHash() const
{
    if (!pData || DataSize == 0) return 0;

    UPInt hVar = GImageBase_BernsteinHash(&Width, sizeof(Width));
    hVar = GImageBase_BernsteinHash(&Height, sizeof(Height), hVar);
    hVar = GImageBase_BernsteinHash(&MipMapCount, sizeof(MipMapCount), hVar);
    hVar = GImageBase_BernsteinHash(pData, DataSize, hVar);
    return hVar;
}

UInt GImageBase::GetMipMapLevelSize(ImageFormat formatArg, UInt wArg, UInt hArg)
{
    UInt levelSizeVar;
    if (formatArg == Image_DXT1)
    levelSizeVar = GTL::gmax(1u, wArg / 4) * GTL::gmax(1u, hArg / 4) * 8;
    else if (formatArg >= Image_DXT3 && formatArg <= Image_DXT5)
    levelSizeVar = GTL::gmax(1u, wArg / 4) * GTL::gmax(1u, hArg / 4) * 16;
    else
    levelSizeVar = GetPitch(formatArg, wArg) * hArg;
    return levelSizeVar;
}

// FUNCTION: 0x00419A00
UByte* GImageBase::GetMipMapLevelData(UInt levelArg, UInt* widthArg, UInt* heightArg, UInt* pitchArg)
{
    if (levelArg > MipMapCount)
    return 0;
    if (levelArg == 0)
    {
        if (widthArg) *widthArg = UInt(Width);
        if (heightArg) *heightArg = UInt(Height);
        if (pitchArg) *pitchArg = UInt(Pitch);
        return pData;
    }

    UInt32 wVar = Width;
    UInt32 hVar = Height;
    UByte* levelDataVar = pData;
    for(UInt iVar = 0; iVar < levelArg; ++iVar)
    {
        levelDataVar += GetMipMapLevelSize(Format, wVar, hVar);
        wVar = GTL::gmax(UInt32(1), wVar/2);
        hVar = GTL::gmax(UInt32(1), hVar/2);
    }
    if (widthArg) *widthArg = UInt(wVar);
    if (heightArg) *heightArg = UInt(hVar);
    if (pitchArg) *pitchArg = UInt(GetPitch(Format, wVar));
    GASSERT(levelDataVar < (pData + DataSize));
    if (levelDataVar < (pData + DataSize))
    return levelDataVar;
    return NULL;
}

GImage::GImage()
{
    Format = Image_None;
    Width =
    Height =
    Pitch = 0;
    pData = 0;
    DataSize= 0;
    MipMapCount = 1;
}

GImage::GImage(ImageFormat formatArg, UInt32 widthArg, UInt32 heightArg)
{
    GFC_DEBUG_WARNING((widthArg <= 0) || (heightArg <=0), "GImage::GImage - creating image with zero size");

    Pitch = GetPitch(formatArg, widthArg);

    DataSize = GetMipMapLevelSize(formatArg, widthArg, heightArg);
    if ((pData = (UByte*)GALLOC(DataSize)) != 0)
    {
        Format = formatArg;
        Width = widthArg;
        Height = heightArg;
        memset(pData, 0, DataSize);
    }
    else
    {
        ClearImageBase();
    }
    MipMapCount = 1;
}

GImage::~GImage()
{
    if (pData)
    GFREE(pData);
}

void GImage::Clear()
{
    if (pData)
    GFREE(pData);
    ClearImageBase();
}

GImage* GImage::CreateImage(ImageFormat formatArg, UInt32 widthArg, UInt32 heightArg)
{
    GImage* imageVar = new GImage(formatArg, widthArg, heightArg);
    if (imageVar->pData && (widthArg !=0) && (heightArg != 0))
    return imageVar;
    imageVar->Release();
    return 0;
}

bool GImage::operator == (const GImage &srcArg) const
{
    if ((Format != srcArg.Format) ||
    (Width != srcArg.Width) ||
    (Height != srcArg.Height) ||
    (Pitch != srcArg.Pitch) ||
    (MipMapCount != srcArg.MipMapCount) ||
    (DataSize != srcArg.DataSize) ||
    (ColorMap.size() != srcArg.ColorMap.size()))
    return 0;

    if (!pData)
    return (bool)(srcArg.pData == 0);

    if (ColorMap.size() && memcmp(&ColorMap[0], &srcArg.ColorMap[0], ColorMap.size() * sizeof(GColor)))
    return 0;

    return memcmp(pData, srcArg.pData, DataSize) == 0;
}

bool GImage::WriteJpeg(GFile* outArg, int qualityArg)
{
    GJPEGOutput* joutVar = GJPEGOutput::Create(outArg, Width, Height, qualityArg);

    for (UInt yVar = 0; yVar < Height; yVar++)
    joutVar->WriteScanline(GetScanline(yVar));

    delete joutVar;

    return 1;
}

// FUNCTION: 0x00419480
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

GImage* GImage::ConvertImage(ImageFormat destFormatArg)
{
    UInt wVar = Width;
    UInt hVar = Height;

    if (Format == destFormatArg)
    {
        AddRef();
        return this;
    }

    GPtr<GImage> dstImageVar = *GImage::CreateImage(destFormatArg, wVar, hVar);
    GASSERT(dstImageVar);

    for (UInt yVar = 0; yVar < hVar; yVar++)
    {
        const UByte* srcScanlineVar = GetScanline(yVar);
        UByte* dstScanlineVar = dstImageVar->GetScanline(yVar);

        if (!ConvertScanline(srcScanlineVar, GetBytesPerPixel()*8, Format, GetPitch(),
        dstScanlineVar, dstImageVar->GetBytesPerPixel()*8, destFormatArg, dstImageVar->GetPitch(), NULL))
        return 0;
    }

    dstImageVar->AddRef();
    return dstImageVar;
}

bool GImage::WriteTga(GFile* outArg)
{
    if (!outArg->IsWritable())
    return false;
    outArg->WriteUByte(0);

    if (Format == Image_A_8)
    outArg->WriteUByte(1);
    else
    outArg->WriteUByte(0);

    if (Format == Image_A_8)
    outArg->WriteUByte(1);
    else
    outArg->WriteUByte(2);

    if (Format == Image_A_8)
    {
        outArg->WriteUInt16(0);
        outArg->WriteUInt16(256);
        outArg->WriteUByte(24);
    }
    else
    {
        outArg->WriteUInt16(0);
        outArg->WriteUInt16(0);
        outArg->WriteUByte(0);
    }
    outArg->WriteUInt16(0);
    outArg->WriteUInt16(0);
    outArg->WriteUInt16((UInt16)Width);
    outArg->WriteUInt16((UInt16)Height);

    if (Format == Image_A_8)
    outArg->WriteUByte(8);
    else if (Format == Image_RGB_888)
    outArg->WriteUByte(24);
    else
    outArg->WriteUByte(32);
    UByte imageDescrVar = 0x20;
    if (Format == Image_ARGB_8888)
    imageDescrVar |= 8;
    outArg->WriteUByte(imageDescrVar);

    if (Format == Image_A_8)
    {

        for (UInt iVar = 0; iVar < 256; ++iVar)
        {
            outArg->WriteUByte(UByte(iVar));
            outArg->WriteUByte(UByte(iVar));
            outArg->WriteUByte(UByte(iVar));
        }
    }

    for (UInt yVar = 0; yVar < Height; yVar++)
    {
        UByte* pVar = GetScanline(yVar);
        if (Format == Image_RGB_888)
        {

            for (UInt xVar = 0, wxVar = Width*3; xVar < wxVar; xVar += 3)
            {
                outArg->WriteUByte(pVar[xVar + 2]);
                outArg->WriteUByte(pVar[xVar + 1]);
                outArg->WriteUByte(pVar[xVar + 0]);
            }
        }
        else if (Format == Image_ARGB_8888)
        {

            for (UInt xVar = 0, wxVar = Width*4; xVar < wxVar; xVar += 4)
            {
                outArg->WriteUByte(pVar[xVar + 2]);
                outArg->WriteUByte(pVar[xVar + 1]);
                outArg->WriteUByte(pVar[xVar + 0]);
                outArg->WriteUByte(pVar[xVar + 3]);
            }
        }
        else if (Format == Image_A_8)
        {

            for (UInt xVar = 0; xVar < Width; ++xVar)
            {
                outArg->WriteUByte(pVar[xVar]);
            }
        }
        else
        {

            GASSERT(0);
        }
    }

    if (!outArg->IsWritable())
    return false;

    return true;
}

GImage* GImage::ReadTga(GFile* inArg, ImageFormat destFormatArg)
{
    if (!inArg || !inArg->IsValid()) return 0;

    UByte idLenVar = inArg->ReadUByte();
    UByte colorMapTypeVar = inArg->ReadUByte();
    UByte imageTypeVar = inArg->ReadUByte();

    GImageColorMap colorMapVar;
    colorMapVar.StartIndex = inArg->ReadUInt16();
    colorMapVar.NumEntries = inArg->ReadUInt16();
    UInt cmEntrySizeVar = inArg->ReadUByte();
    if (cmEntrySizeVar > 0 && cmEntrySizeVar != 24 && cmEntrySizeVar != 32)
    return 0;

    inArg->ReadUInt16();
    inArg->ReadUInt16();

    UInt16 widthVar = inArg->ReadUInt16();
    UInt16 heightVar = inArg->ReadUInt16();

    UByte bitsPerPixelVar = inArg->ReadUByte();
    UByte imageDescrVar = inArg->ReadUByte();

    if (!((colorMapTypeVar == 0 && imageTypeVar == 2) || (colorMapTypeVar == 1 && imageTypeVar == 1)))
    {

        return 0;
    }
    if (idLenVar > 0)
    inArg->SkipBytes(idLenVar);

    ImageFormat formatVar;
    SInt srcScanLineSizeVar, dstScanLineSizeVar;
    switch(bitsPerPixelVar)
    {
        case 8: formatVar = Image_P_8; srcScanLineSizeVar = widthVar; break;
        case 24: formatVar = Image_RGB_888; srcScanLineSizeVar = widthVar*3; break;
        case 32: formatVar = Image_ARGB_8888; srcScanLineSizeVar = widthVar*4; break;
        default: return 0;
    }

    UByte destBitsPerPixelVar = bitsPerPixelVar;
    if (destFormatArg == Image_None)
    {
#if (!defined(GFC_OS_PSP) && !defined(GFC_OS_PS2))
        if (formatVar == Image_P_8)
        {

            if (cmEntrySizeVar < 32)
            {
                destFormatArg = Image_RGB_888;
                dstScanLineSizeVar = widthVar*3;
                destBitsPerPixelVar = 24;
            }
            else
            {
                destFormatArg = Image_ARGB_8888;
                dstScanLineSizeVar = widthVar*4;
                destBitsPerPixelVar = 32;
            }
        }
        else
#endif
        {
            destFormatArg = formatVar;
            dstScanLineSizeVar = srcScanLineSizeVar;
        }
    }
    else
    {
        switch(destFormatArg)
        {
            case Image_A_8: destBitsPerPixelVar = 8; dstScanLineSizeVar = widthVar; break;
            case Image_P_8: destBitsPerPixelVar = 8; dstScanLineSizeVar = widthVar; break;
            case Image_RGB_888: destBitsPerPixelVar = 24; dstScanLineSizeVar = widthVar*3; break;
            case Image_ARGB_8888: destBitsPerPixelVar = 32; dstScanLineSizeVar = widthVar*4; break;
            default:
            return 0;
        }
    }

    if (colorMapTypeVar == 1 && imageTypeVar == 1)
    {

        UInt entrySizeInBytesVar = ((cmEntrySizeVar+7)/8);
        if (entrySizeInBytesVar*colorMapVar.NumEntries > sizeof(colorMapVar.Entries))
        return 0;
        if (cmEntrySizeVar == 32)
        colorMapVar.HasAlpha = true;
        else
        colorMapVar.HasAlpha = false;
        for (UInt iVar = 0; iVar < colorMapVar.NumEntries; ++iVar)
        {
            colorMapVar.Entries[iVar].R = inArg->ReadUByte();
            colorMapVar.Entries[iVar].G = inArg->ReadUByte();
            colorMapVar.Entries[iVar].B = inArg->ReadUByte();
            if (cmEntrySizeVar == 32)
            colorMapVar.Entries[iVar].A = inArg->ReadUByte();
            else
            colorMapVar.Entries[iVar].A = 0xFF;
        }
    }

    GPtr<GImage> imageVar = *CreateImage(destFormatArg, widthVar, heightVar);
    if (imageVar)
    {
        UByte* scanlineVar = 0;
        UByte scanlineBufVar[4096 * 4];
        if (UInt(srcScanLineSizeVar) > sizeof(scanlineBufVar))
        scanlineVar = (UByte*)GALLOC(srcScanLineSizeVar);
        else
        scanlineVar = scanlineBufVar;

        int yslVar = (imageDescrVar & 0x20) ? 0 : heightVar - 1;
        UInt yVar;
        for (yVar = 0; yVar < heightVar; yVar++)
        {

            unsigned char* rgbDataVar = imageVar->GetScanline(GTL::gabs(yslVar));
            unsigned char* curScanlineVar;
            if (formatVar == destFormatArg)
            curScanlineVar = rgbDataVar;
            else
            curScanlineVar = scanlineVar;
            if (inArg->Read(curScanlineVar, srcScanLineSizeVar) != srcScanLineSizeVar)
            break;

            if (formatVar == Image_ARGB_8888)
            {

                for (UInt xVar = 0, wxVar = widthVar*4; xVar < wxVar; xVar += 4)
                {
                    UByte bVar = curScanlineVar[xVar];
                    curScanlineVar[xVar] = curScanlineVar[xVar + 2];
                    curScanlineVar[xVar + 2] = bVar;
                }
            }
            else if (formatVar == Image_RGB_888)
            {

                for (UInt xVar = 0, wxVar = widthVar*3; xVar < wxVar; xVar += 3)
                {
                    UByte bVar = curScanlineVar[xVar];
                    curScanlineVar[xVar] = curScanlineVar[xVar + 2];
                    curScanlineVar[xVar + 2] = bVar;
                }
            }
            else if (destFormatArg == Image_P_8)
            {
                imageVar->ColorMap.resize(colorMapVar.NumEntries);
                for (UInt iVar = 0; iVar < colorMapVar.NumEntries; ++iVar)
                imageVar->ColorMap[iVar].SetRGBA(colorMapVar.Entries[iVar].R, colorMapVar.Entries[iVar].G, colorMapVar.Entries[iVar].B, colorMapVar.Entries[iVar].A);
            }
            if (formatVar != destFormatArg)
            {
                if (!ConvertScanline(scanlineVar, bitsPerPixelVar, formatVar, srcScanLineSizeVar,
                rgbDataVar, destBitsPerPixelVar, destFormatArg, dstScanLineSizeVar, &colorMapVar))
                break;
            }
            --yslVar;
        }
        if (scanlineVar && scanlineVar != scanlineBufVar) GFREE(scanlineVar);

        if (yVar < heightVar)
        return 0;
    }

    imageVar->AddRef();
    return imageVar;
}

GImage* GImage::ReadJpeg(const char* filenameArg)
{
#ifdef GFC_USE_SYSFILE
    GSysFile inVar(filenameArg);
    if (inVar.IsValid())
    return ReadJpeg(&inVar);
#else
    GUNUSED(filenameArg);
    GFC_DEBUG_WARNING(1, "GImage::ReadJpeg with filename failed - GFC_USE_SYSFILE not defined");
#endif
    return 0;
}

GImage* GImage::ReadJpeg(GFile* inArg)
{
    GJPEGInput* jinVar = GJPEGInput::Create(inArg);
    if (!jinVar) return 0;

    GImage* imageVar;
    if (!jinVar->IsErrorOccurred())
    {
        imageVar = CreateImage(Image_RGB_888, jinVar->GetWidth(), jinVar->GetHeight());
        if (imageVar)
        {
            for (UInt yVar = 0; yVar < imageVar->Height; yVar++)
            {
                if (!jinVar->ReadScanline(imageVar->GetScanline(yVar)))
                {
                    imageVar->Release();
                    imageVar = NULL;
                    break;
                }
            }
        }
    }
    else
    imageVar = NULL;
    delete jinVar;
    return imageVar;
}

GImage* GImage::ReadSwfJpeg2(GFile* inArg)
{
    GJPEGInput* jinVar = GJPEGInput::CreateSwfJpeg2HeaderOnly(inArg);
    if (!jinVar) return 0;

    GImage* imageVar;
    if (!jinVar->IsErrorOccurred())
    imageVar = ReadSwfJpeg2WithTables(jinVar);
    else
    imageVar = NULL;
    delete jinVar;
    return imageVar;
}

GImage* GImage::ReadSwfJpeg2WithTables(GJPEGInput* jinArg)
{
    if (!jinArg || jinArg->IsErrorOccurred())
    return NULL;

    jinArg->StartImage();

    GImage* imageVar = CreateImage(Image_RGB_888, jinArg->GetWidth(), jinArg->GetHeight());
    if (imageVar)
    {
        for (UInt yVar = 0; yVar < jinArg->GetHeight(); yVar++)
        {
            if (!jinArg->ReadScanline(imageVar->GetScanline(yVar)))
            {
                imageVar->Release();
                imageVar = NULL;
                break;
            }
        }
    }

    jinArg->FinishImage();
    return imageVar;
}

GImage* GImage::ReadSwfJpeg3(GFile* inArg)
{
    GJPEGInput* jinVar = GJPEGInput::CreateSwfJpeg2HeaderOnly(inArg);
    if (jinVar == NULL) return NULL;

    GImage* imageVar = NULL;
    if (!jinVar->IsErrorOccurred())
    {
        if (jinVar->StartImage())
        {
            imageVar = CreateImage(Image_ARGB_8888, jinVar->GetWidth(), jinVar->GetHeight());
            if (imageVar)
            {
                UInt widthVar = imageVar->Width;
                UByte* lineVar = (UByte*)GALLOC(3*widthVar);

                for (UInt yVar = 0; yVar < jinVar->GetHeight(); yVar++)
                {
                    if (!jinVar->ReadScanline(lineVar))
                    {
                        imageVar->Release();
                        imageVar = NULL;
                        break;
                    }

                    UByte* dataVar = imageVar->GetScanline(yVar);
                    for (UInt xVar = 0; xVar < widthVar; xVar++)
                    {
                        dataVar[4*xVar+0] = lineVar[3*xVar+0];
                        dataVar[4*xVar+1] = lineVar[3*xVar+1];
                        dataVar[4*xVar+2] = lineVar[3*xVar+2];
                        dataVar[4*xVar+3] = 255;
                    }
                }

                GFREE(lineVar);
            }

            jinVar->FinishImage();
        }
    }
    delete jinVar;

    return imageVar;
}

static const UByte* ParseUInt32(const UByte* bufArg, UInt32* valArg)
{
    *valArg = GByteUtil::LEToSystem(*(UInt32*)bufArg);
    return bufArg + 4;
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
static bool GImage_ParseDDSHeader(GImageBase* imageArg, const UByte* bufArg, const UByte** dataArg, GImage_DDSFormatDescr* pDDSFmtArg)
{
    enum {
        GFx_DDSD_CAPS =0x00000001l,
        GFx_DDSD_HEIGHT =0x00000002l,
        GFx_DDSD_WIDTH =0x00000004l,
        GFx_DDSD_PITCH =0x00000008l,
        GFx_DDSD_BACKBUFFERCOUNT =0x00000020l,
        GFx_DDSD_ZBUFFERBITDEPTH =0x00000040l,
        GFx_DDSD_ALPHABITDEPTH =0x00000080l,
        GFx_DDSD_LPSURFACE =0x00000800l,
        GFx_DDSD_PIXELFORMAT =0x00001000l,
        GFx_DDSD_CKDESTOVERLAY =0x00002000l,
        GFx_DDSD_CKDESTBLT =0x00004000l,
        GFx_DDSD_CKSRCOVERLAY =0x00008000l,
        GFx_DDSD_CKSRCBLT =0x00010000l,
        GFx_DDSD_MIPMAPCOUNT =0x00020000l,
        GFx_DDSD_REFRESHRATE =0x00040000l,
        GFx_DDSD_LINEARSIZE =0x00080000l,
        GFx_DDSD_TEXTURESTAGE =0x00100000l,
        GFx_DDSD_FVF =0x00200000l,
        GFx_DDSD_SRCVBHANDLE =0x00400000l,
        GFx_DDSD_DEPTH =0x00800000l
    };
    UInt32 flagsVar;
    UInt32 vVar;
    bufArg = ParseUInt32(bufArg, &flagsVar);

    bufArg = ParseUInt32(bufArg, &vVar);
    if (flagsVar & GFx_DDSD_HEIGHT)
    imageArg->Height = vVar;

    bufArg = ParseUInt32(bufArg, &vVar);
    if (flagsVar & GFx_DDSD_WIDTH)
    imageArg->Width = vVar;
    bufArg = ParseUInt32(bufArg, &vVar);
    if (flagsVar & GFx_DDSD_PITCH)
    imageArg->Pitch = vVar;

    bufArg = ParseUInt32(bufArg, &vVar);

    bufArg = ParseUInt32(bufArg, &vVar);
    if (flagsVar & GFx_DDSD_MIPMAPCOUNT)
    imageArg->MipMapCount = vVar;

    bufArg += 11 * 4;

    if (flagsVar & GFx_DDSD_PIXELFORMAT)
    {

        bufArg = ParseUInt32(bufArg, &vVar);
        if (vVar != 32)
        {
            GASSERT(0);
            return false;
        }
        enum GFx_DDPIXELFORMAT
        {
            GFx_DDPF_ALPHAPIXELS =0x00000001l,
            GFx_DDPF_ALPHA =0x00000002l,
            GFx_DDPF_FOURCC =0x00000004l,
            GFx_DDPF_PALETTEINDEXED4 =0x00000008l,
            GFx_DDPF_PALETTEINDEXEDTO8 =0x00000010l,
            GFx_DDPF_PALETTEINDEXED8 =0x00000020l,
            GFx_DDPF_RGB =0x00000040l,
            GFx_DDPF_COMPRESSED =0x00000080l
        };
        UInt32 fflagsVar;
        bufArg = ParseUInt32(bufArg, &fflagsVar);
        bufArg = ParseUInt32(bufArg, &vVar);
        if (fflagsVar & GFx_DDPF_FOURCC)
        {
            if (vVar == 0x35545844)
            imageArg->Format = GImage::Image_DXT5;
            else if (vVar == 0x33545844)
            imageArg->Format = GImage::Image_DXT3;
            else if (vVar == 0x31545844)
            imageArg->Format = GImage::Image_DXT1;
            bufArg += 20;
        }
        else if ((fflagsVar & GFx_DDPF_RGB) || (fflagsVar & GFx_DDPF_ALPHA))
        {

            UInt32 bitCountVar;
            bufArg = ParseUInt32(bufArg, &bitCountVar);
            if (pDDSFmtArg) pDDSFmtArg->RGBBitCount = bitCountVar;
            switch(bitCountVar)
            {
                case 32: imageArg->Format = GImage::Image_ARGB_8888; break;
                case 24: imageArg->Format = GImage::Image_RGB_888; break;
                case 8:
                if (fflagsVar & GFx_DDPF_ALPHA)
                {
                    imageArg->Format = GImage::Image_A_8;
                    break;
                }
                default: GASSERT(0);
            }
            if (!(flagsVar & GFx_DDSD_PITCH))
            imageArg->Pitch = imageArg->Width*(bitCountVar/8);

            bufArg = ParseUInt32(bufArg, &vVar);
            if (pDDSFmtArg) pDDSFmtArg->RBitMask = vVar;
            bufArg = ParseUInt32(bufArg, &vVar);
            if (pDDSFmtArg) pDDSFmtArg->GBitMask = vVar;
            bufArg = ParseUInt32(bufArg, &vVar);
            if (pDDSFmtArg) pDDSFmtArg->BBitMask = vVar;
            bufArg = ParseUInt32(bufArg, &vVar);
            if (pDDSFmtArg && (fflagsVar & GFx_DDPF_ALPHAPIXELS))
            {
                pDDSFmtArg->ABitMask = vVar;
                pDDSFmtArg->HasAlpha = true;
            }

            if (vVar == 0 && bitCountVar == 32)
            {
                GASSERT(0);

            }
        }
        GASSERT(imageArg->Format != GImage::Image_None);
        if (imageArg->Format == GImage::Image_None)
        return false;
    }
    else
    bufArg += 32;
    bufArg += 16;
    bufArg += 4;
    if (dataArg) *dataArg = bufArg;
    return true;
}

// FUNCTION: 0x00419920
static UByte GFx_CalcShiftByMask(UInt32 maskArg)
{
    UInt shiftsVar = 0;

    if (maskArg == 0) return 0;

    if ((maskArg & 0xFFFFFFu) == 0)
    {
        maskArg >>= 24;
        shiftsVar += 24;
    }
    else if ((maskArg & 0xFFFFu) == 0)
    {
        maskArg >>= 16;
        shiftsVar += 16;
    }
    else if ((maskArg & 0xFFu) == 0)
    {
        maskArg >>= 8;
        shiftsVar += 8;
    }
    while((maskArg & 1) == 0)
    {
        maskArg >>= 1;
        ++shiftsVar;
    }
    return UByte(shiftsVar);
}

// FUNCTION: 0x00419AD0
static bool PostProcessUDDSData(GImage* imageArg, const GImage_DDSFormatDescr& ddsFmtArg)
{
    if (!imageArg->IsDataCompressed() &&
    (imageArg->Format == GImage::Image_ARGB_8888 || imageArg->Format == GImage::Image_RGB_888))
    {
        UByte shiftRVar = UByte(GFx_CalcShiftByMask(ddsFmtArg.RBitMask));
        UByte shiftGVar = UByte(GFx_CalcShiftByMask(ddsFmtArg.GBitMask));
        UByte shiftBVar = UByte(GFx_CalcShiftByMask(ddsFmtArg.BBitMask));
        UByte shiftAVar = UByte(GFx_CalcShiftByMask(ddsFmtArg.ABitMask));

        for (UInt curlevelVar = 0; curlevelVar < imageArg->MipMapCount; ++curlevelVar)
        {
            UInt wVar, hVar;
            UInt itchVar;
            UByte* imgDataVar = imageArg->GetMipMapLevelData(curlevelVar, &wVar, &hVar, &itchVar);
            GASSERT(imgDataVar);
            if (!imgDataVar)
            return false;
            for (UInt yVar = 0; yVar < hVar; yVar++)
            {
                UByte* pVar = imgDataVar + itchVar*yVar;
                if (imageArg->Format == GImage::Image_RGB_888)
                {
                    for (UInt xVar = 0, wxVar = wVar*3; xVar < wxVar; xVar += 3)
                    {
                        UInt32 valVar = pVar[xVar + 0] | (UInt32(pVar[xVar + 1]) << 8) | (UInt32(pVar[xVar + 2]) << 16);
                        pVar[xVar + 2] = UByte((valVar >> shiftBVar) & 0xFF);
                        pVar[xVar + 1] = UByte((valVar >> shiftGVar) & 0xFF);
                        pVar[xVar + 0] = UByte((valVar >> shiftRVar) & 0xFF);
                    }
                }
                else if (imageArg->Format == GImage::Image_ARGB_8888)
                {
                    for (UInt xVar = 0, wxVar = wVar*4; xVar < wxVar; xVar += 4)
                    {
                        UInt32 valVar = pVar[xVar + 0] | (UInt32(pVar[xVar + 1]) << 8) | (UInt32(pVar[xVar + 2]) << 16) | (UInt32(pVar[xVar + 3]) << 24);
                        pVar[xVar + 2] = UByte((valVar >> shiftBVar) & 0xFF);
                        pVar[xVar + 1] = UByte((valVar >> shiftGVar) & 0xFF);
                        pVar[xVar + 0] = UByte((valVar >> shiftRVar) & 0xFF);
                        if (ddsFmtArg.HasAlpha)
                        pVar[xVar + 3] = UByte((valVar >> shiftAVar) & 0xFF);
                        else
                        pVar[xVar + 3] = 0xFF;
                    }
                }
            }
        }
    }
    return true;
}

GImage* GImage::ReadDDS(GFile* inArg)
{
    if (!inArg->IsValid())
    return false;

    GImageBase imageBaseVar;
    GImage * imageVar = 0;

    SInt fileSizeVar = inArg->GetLength();
    UInt32 fourccVar = inArg->ReadUInt32();
    if (fourccVar != 0x20534444)
    return 0;

    UInt32 szVar = inArg->ReadUInt32();
    if (szVar != 124)
    return 0;
    UByte bufVar[256];
    if (inArg->Read(bufVar, 120) != 120)
    return 0;

    imageBaseVar.ClearImageBase();
    GImage_DDSFormatDescr ddsFmtVar;
    if (!GImage_ParseDDSHeader(&imageBaseVar, bufVar, 0, &ddsFmtVar))
    return 0;

    if ((imageVar = new GImage())==0)
    return 0;
    imageVar->Format = imageBaseVar.Format;
    imageVar->Height = imageBaseVar.Height;
    imageVar->Width = imageBaseVar.Width;
    imageVar->Pitch = imageBaseVar.Pitch;
    imageVar->MipMapCount = imageBaseVar.MipMapCount;

    SInt dataSizeVar = fileSizeVar - inArg->Tell();
    UByte* dataVar = (UByte*)GALLOC(dataSizeVar);
    if (!dataVar)
    {
        imageVar->Release();
        return 0;
    }

    if (inArg->Read(dataVar, dataSizeVar) != dataSizeVar)
    {
        imageVar->Release();
        GFREE(dataVar);
        return 0;
    }

#ifdef GFC_OS_XBOX360
    if (imageVar->IsDataCompressed())
    {

        UInt16 *pidata = (UInt16*)dataVar;
        SInt i;
        for (i=0; i<dataSizeVar/2; i++)
        {
            *pidata = GByteUtil::LEToSystem(*pidata);
            pidata++;
        }
    }
#endif

    imageVar->pData = dataVar;
    imageVar->DataSize = dataSizeVar;

    if (!PostProcessUDDSData(imageVar, ddsFmtVar))
    {
        imageVar->Release();
        return 0;
    }

    return imageVar;
}

GImage* GImage::ReadDDSFromMemory(const UByte* ddsDataArg, UPInt dataSizeArg)
{
    GImage * imageVar = 0;
    const UByte* dataVar;

    UInt32 fourccVar;
    ddsDataArg = ParseUInt32(ddsDataArg, &fourccVar);
    if (fourccVar != 0x20534444)
    return 0;

    UInt32 szVar;
    ddsDataArg = ParseUInt32(ddsDataArg, &szVar);
    if (szVar != 124)
    return 0;

    if ((imageVar = new GImage()) == 0)
    return 0;

    GImage_DDSFormatDescr ddsFmtVar;
    if (!GImage_ParseDDSHeader(imageVar, ddsDataArg, &dataVar, &ddsFmtVar))
    {
        imageVar->Release();
        return 0;
    }

    imageVar->DataSize = (UInt)(dataSizeArg - (dataVar - ddsDataArg));
    imageVar->pData = (UByte*)GALLOC(imageVar->DataSize);
    if (!imageVar->pData)
    {
        imageVar->Release();
        return 0;
    }

    memcpy(imageVar->pData, dataVar, imageVar->DataSize);

#ifdef GFC_OS_XBOX360
    if (imageVar->IsDataCompressed())
    {

        UInt16 *pidata = (UInt16*)imageVar->pData;
        UInt i;
        for (i = 0; i < imageVar->DataSize/2; i++)
        {
            *pidata = GByteUtil::LEToSystem(*pidata);
            pidata++;
        }
    }
#endif

    if (!PostProcessUDDSData(imageVar, ddsFmtVar))
    {
        imageVar->Release();
        return 0;
    }

    return imageVar;
}

GImage* GImage::ReadPng(const char* filenameArg)
{
#ifdef GFC_USE_SYSFILE
    GSysFile inVar(filenameArg);
    if (inVar.IsValid())
    return ReadPng(&inVar);
#else
    GUNUSED(filenameArg);
    GFC_DEBUG_WARNING(1, "GImage::ReadPng with filename failed - GFC_USE_SYSFILE not defined");
#endif
    return 0;
}

#ifdef GFC_USE_LIBPNG
#include "gfx/png.h"

#ifdef GFC_CC_MSVC

#pragma warning(disable:4611)
#endif

struct GFxPngContext
{
    png_structp png_ptr;
    png_infop info_ptr;
    png_uint_32 width, height;
    int bitDepth;
    int colorType;
    png_uint_32 ulRowBytes;
    char errorMessage[100];
    char filePath[256];
};

static void
png_read_data(png_structp png_ptr, png_bytep data, png_size_t length)
{
    GFile* pfile = reinterpret_cast<GFile*>(png_ptr->io_ptr);
    SInt check = pfile->Read(data, (SInt)length);

    if (check < 0 || ((png_size_t)check) != length)
    {
        png_error(png_ptr, "Read Error.");
    }
}

static void
png_error_handler(png_structp png_ptr, png_const_charp msg)
{
    size_t mlen = gfc_strlen(msg);

    GFxPngContext *pcontext = (GFxPngContext*)png_get_error_ptr(png_ptr);
    if (mlen < sizeof(pcontext->errorMessage))
    gfc_strcpy(pcontext->errorMessage, sizeof(pcontext->errorMessage), msg);
    else
    {
        gfc_strncpy(pcontext->errorMessage, sizeof(pcontext->errorMessage), msg, sizeof(pcontext->errorMessage) - 1);
        pcontext->errorMessage[sizeof(pcontext->errorMessage) - 1] = 0;
    }
    longjmp(png_ptr->jmpbuf, 1);
}

static
int GFxPngReadInfo(GFxPngContext* context)
{
    double dGamma;
    png_color_16 *pBackground;

    if (setjmp(png_jmpbuf(context->png_ptr)))
    {
        GFC_DEBUG_WARNING2(1, "GImage::ReadPng failed - Can't read info from file %s, error - %s\n",
        context->filePath, context->errorMessage);
        return 0;
    }

    png_set_sig_bytes(context->png_ptr, 8);

    png_read_info(context->png_ptr, context->info_ptr);

    png_get_IHDR(context->png_ptr, context->info_ptr, &context->width, &context->height, &context->bitDepth,
    &context->colorType, NULL, NULL, NULL);

    if (context->bitDepth == 16)
    png_set_strip_16(context->png_ptr);

    if (context->colorType == PNG_COLOR_TYPE_PALETTE)
    png_set_palette_to_rgb(context->png_ptr);

    if (context->bitDepth < 8)
    png_set_gray_1_2_4_to_8(context->png_ptr);

    if (png_get_valid(context->png_ptr, context->info_ptr, PNG_INFO_tRNS))
    png_set_tRNS_to_alpha(context->png_ptr);

    if (context->colorType == PNG_COLOR_TYPE_GRAY ||
    context->colorType == PNG_COLOR_TYPE_GRAY_ALPHA)
    png_set_gray_to_rgb(context->png_ptr);

    if (png_get_bKGD(context->png_ptr, context->info_ptr, &pBackground))
    {
        png_set_background(context->png_ptr, pBackground, PNG_BACKGROUND_GAMMA_FILE, 1, 1.0);
    }

    if (png_get_gAMA(context->png_ptr, context->info_ptr, &dGamma))
    png_set_gamma(context->png_ptr, (double) 2.2, dGamma);

    png_read_update_info(context->png_ptr, context->info_ptr);

    png_get_IHDR(context->png_ptr, context->info_ptr, &context->width, &context->height, &context->bitDepth,
    &context->colorType, NULL, NULL, NULL);

    context->ulRowBytes = png_get_rowbytes(context->png_ptr, context->info_ptr);

    return 1;
}

static
int GFxPngReadData(GFxPngContext* context, png_byte **ppbRowPointers)
{
    if (setjmp(png_jmpbuf(context->png_ptr)))
    {
        GFC_DEBUG_WARNING2(1, "GImage::ReadPng failed - Can't read data from file %s, error - %s\n",
        context->filePath, context->errorMessage);
        return 0;
    }

    png_read_image(context->png_ptr, ppbRowPointers);

    png_read_end(context->png_ptr, NULL);

    return 1;
}
#endif

GImage* GImage::ReadPng(GFile* inArg)
{
#ifdef GFC_USE_LIBPNG
    png_byte pbSig[8];
    png_byte *pbImageData;
    png_byte **ppbRowPointers = NULL;
    ImageFormat destFormat;
    UInt srcScanLineSize;

    if (!inArg)
    return NULL;

    GFxPngContext context;
    memset(&context, 0, sizeof(context));

    const char* ppath = inArg->GetFilePath();
    gfc_strcpy(context.filePath, sizeof(context.filePath), ppath);

    if (inArg->Read(pbSig, 8) != 8 || !png_check_sig(pbSig, 8))
    {
        GFC_DEBUG_WARNING1(1, "GImage::ReadPng failed - Can't read signature from file %s\n",
        context.filePath);
        return NULL;
    }

    context.png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, (png_voidp)&context,
    (png_error_ptr)png_error_handler, NULL);
    if (!context.png_ptr)
    {
        GFC_DEBUG_WARNING1(1, "GImage::ReadPng failed - Can't create read struct for file %s\n",
        context.filePath);
        return NULL;
    }

    context.info_ptr = png_create_info_struct(context.png_ptr);
    if (!context.info_ptr)
    {
        GFC_DEBUG_WARNING1(1, "GImage::ReadPng failed - Can't create info struct for file %s\n",
        context.filePath);
        png_destroy_read_struct(&context.png_ptr, NULL, NULL);
        return NULL;
    }

    png_set_read_fn(context.png_ptr, (png_voidp)inArg, png_read_data);

    if (!GFxPngReadInfo(&context))
    {

        png_destroy_read_struct(&context.png_ptr, &context.info_ptr, NULL);
        return NULL;
    }

    switch(context.colorType)
    {
        case PNG_COLOR_TYPE_RGB: destFormat = Image_RGB_888; srcScanLineSize = context.width*3; break;
        case PNG_COLOR_TYPE_RGB_ALPHA: destFormat = Image_ARGB_8888; srcScanLineSize = context.width*4; break;
        default: destFormat = Image_None; break;
    }
    if (context.ulRowBytes != 0)
    srcScanLineSize = context.ulRowBytes;

    srcScanLineSize = (srcScanLineSize + 3) & (~3u);

    if (destFormat != Image_None)
    {

        GPtr<GImage> pimage = *CreateImage(destFormat, context.width, context.height);
        if (pimage)
        {
            pbImageData = (png_byte*)pimage->GetScanline(0);

            if ((ppbRowPointers = (png_bytepp) GALLOC((context.height)
            * sizeof(png_bytep))) == NULL)
            {
                GFC_DEBUG_WARNING1(1, "GImage::ReadPng failed - Out of memory, file %s\n",
                context.filePath);
                png_destroy_read_struct(&context.png_ptr, &context.info_ptr, NULL);
                return NULL;
            }

            for (UInt i = 0; i < context.height; i++)
            ppbRowPointers[i] = pbImageData + i * srcScanLineSize;

            if (!GFxPngReadData(&context, ppbRowPointers))
            {
                png_destroy_read_struct(&context.png_ptr, &context.info_ptr, NULL);
                GFREE(ppbRowPointers);
                return NULL;
            }
            png_destroy_read_struct(&context.png_ptr, &context.info_ptr, NULL);

            GFREE(ppbRowPointers);

            pimage->AddRef();
            return pimage;
        }
    }
    png_destroy_read_struct(&context.png_ptr, &context.info_ptr, NULL);
    return NULL;

#else
    GUNUSED(inArg);
    GFC_DEBUG_WARNING(1, "GImage::ReadPng failed - GFC_USE_LIBPNG not defined");
    return NULL;
#endif
}
