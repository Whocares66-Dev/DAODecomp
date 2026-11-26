// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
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

    GPtr<GImage> dstImageVar = *GImage::Create(destFormatArg, wVar, hVar);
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

// FUNCTION: 0x00419730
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

#endif
