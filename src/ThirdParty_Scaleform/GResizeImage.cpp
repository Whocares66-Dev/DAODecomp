// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTypes.h"
#include "gfx/GMemory.h"
#include "gfx/GResizeImage.h"

typedef void (*GImageFilterBilinearFunc)(UByte* pDst,
    const UByte* pSrc1, const UByte* pSrc2,
    const UByte* pSrc3, const UByte* pSrc4,
    int xFract, int yFract);

template<class FilterFunction>
static void
GImageResizeFilter2x2(      UByte* pDst, int dstWidth, int dstHeight, int dstPitch, int dstBpp,
                      const UByte* pSrc, int srcWidth, int srcHeight, int srcPitch, int srcBpp,
                      FilterFunction filter)
{
    GPodVector<int> srcCoordX;
    srcCoordX.allocate(dstWidth);
    int x, y;
    int offset = GImgSubpixelOffset * srcWidth / dstWidth;

    GLinearInterpolator ix(offset,
                           offset + (srcWidth << GImgSubpixelShift),
                           dstWidth);

    for (x = 0; x < dstWidth; x++)
    {
        srcCoordX[x] = ix.y() - GImgSubpixelOffset;
        ++ix;
    }

    offset = GImgSubpixelOffset * srcHeight / dstHeight;
    GLinearInterpolator iy(offset,
                           offset + (srcHeight << GImgSubpixelShift),
                           dstHeight);

    UByte* pDst2 = pDst;

    for (y = 0; y < dstHeight; y++)
    {
        int yFract = iy.y() - GImgSubpixelOffset;
        int yInt   = yFract >> GImgSubpixelShift;
        yFract    &= GImgSubpixelMask;

        const UByte* pSrcRow1 = (yInt < 0) ? pSrc : pSrc + srcPitch * yInt;
        ++yInt;
        if (yInt >= srcHeight) yInt = srcHeight - 1;
        const UByte* pSrcRow2 = pSrc + srcPitch * yInt;

        UByte* pDst3 = pDst2;
        int xInt, xFract, x1, x2;

        for (x = 0; x < dstWidth; x++)
        {
            xFract  = srcCoordX[x];
            xInt    = xFract >> GImgSubpixelShift;
            xFract &= GImgSubpixelMask;
            if (xInt >= 0) break;
            filter(pDst3,
                   pSrcRow1, pSrcRow1,
                   pSrcRow2, pSrcRow2,
                   xFract, yFract);
            pDst3 += dstBpp;
        }

        int srcWidth1 = srcWidth - 1;
        for (; x < dstWidth; x++)
        {
            xFract  = srcCoordX[x];
            xInt    = xFract >> GImgSubpixelShift;
            xFract &= GImgSubpixelMask;
            if (xInt >= srcWidth1) break;
            x1 =  xInt      * srcBpp;
            x2 = (xInt + 1) * srcBpp;
            filter(pDst3,
                   pSrcRow1 + x1, pSrcRow1 + x2,
                   pSrcRow2 + x1, pSrcRow2 + x2,
                   xFract, yFract);
            pDst3 += dstBpp;
        }

        pSrcRow1 += (srcWidth - 1) * srcBpp;
        pSrcRow2 += (srcWidth - 1) * srcBpp;
        for (; x < dstWidth; x++)
        {
            xFract = srcCoordX[x] & GImgSubpixelMask;
            filter(pDst3,
                   pSrcRow1, pSrcRow1,
                   pSrcRow2, pSrcRow2,
                   xFract, yFract);
            pDst3 += dstBpp;
        }

        ++iy;
        pDst2 += dstPitch;
    }
}

// FUNCTION: 0x009E1350 GImageResizeFilter2x2
template void GImageResizeFilter2x2<GImageFilterBilinearFunc>(
    UByte*, int, int, int, int,
    const UByte*, int, int, int, int,
    GImageFilterBilinearFunc);
