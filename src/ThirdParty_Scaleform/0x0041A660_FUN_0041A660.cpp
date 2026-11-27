// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include "gfx/GFile.h"
#include "gfx/GStd.h"

namespace GTL {
template<> inline __declspec(noinline) void garray_base<GColor, garray<GColor> >::Clear()
{
    Size_ = 0;
    BufferPolicy p = get_size_policy();
    if (p == 0 || ((p & Buffer_NoShrink) == 0 && (p & Buffer_NoClear) == 0))
    {
        BufferSize &= (UPInt(Buffer_PolicyMask) << Buffer_PolicyShift);
        if (Buffer)
        {
            GFREE(Buffer);
            Buffer = 0;
        }
    }
}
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

// Reads a DDS image from a GFile stream.
// FUNCTION: 0x0041A660
GImage* GImage::ReadDDS(GFile* inArg)
{
    if (!inArg->IsValid())
    return false;

    GImageBase imageBaseVar;
    GImage* imageVar = 0;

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

    imageVar->pData = dataVar;
    imageVar->DataSize = dataSizeVar;

    if (!PostProcessUDDSData(imageVar, ddsFmtVar))
    {
        imageVar->Release();
        return 0;
    }

    return imageVar;
}
