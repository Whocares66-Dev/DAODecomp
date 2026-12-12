// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTypes.h"
#include "gfx/GMemory.h"
#include "GResizeImage.h"

template <class FilterFunction>
static void GImageResizeFilter2x2(UByte *pDst, int dstWidth, int dstHeight, int dstPitch, int dstBpp, const UByte *pSrc,
                                  int srcWidth, int srcHeight, int srcPitch, int srcBpp, FilterFunction filter)
{
    GPodVector<int> srcCoordX;
    srcCoordX.allocate(dstWidth);
    int x, y;
    int offset = GImgSubpixelOffset * srcWidth / dstWidth;

    GLinearInterpolator ix(offset, offset + (srcWidth << GImgSubpixelShift), dstWidth);

    for (x = 0; x < dstWidth; x++)
    {
        srcCoordX[x] = ix.y() - GImgSubpixelOffset;
        ++ix;
    }

    offset = GImgSubpixelOffset * srcHeight / dstHeight;
    GLinearInterpolator iy(offset, offset + (srcHeight << GImgSubpixelShift), dstHeight);

    UByte *pDst2 = pDst;

    for (y = 0; y < dstHeight; y++)
    {
        int yFract = iy.y() - GImgSubpixelOffset;
        int yInt = yFract >> GImgSubpixelShift;
        yFract &= GImgSubpixelMask;

        const UByte *pSrcRow1 = (yInt < 0) ? pSrc : pSrc + srcPitch * yInt;
        ++yInt;
        if (yInt >= srcHeight)
            yInt = srcHeight - 1;
        const UByte *pSrcRow2 = pSrc + srcPitch * yInt;

        UByte *pDst3 = pDst2;
        int xInt, xFract, x1, x2;

        for (x = 0; x < dstWidth; x++)
        {
            xFract = srcCoordX[x];
            xInt = xFract >> GImgSubpixelShift;
            xFract &= GImgSubpixelMask;
            if (xInt >= 0)
                break;
            filter(pDst3, pSrcRow1, pSrcRow1, pSrcRow2, pSrcRow2, xFract, yFract);
            pDst3 += dstBpp;
        }

        int srcWidth1 = srcWidth - 1;
        for (; x < dstWidth; x++)
        {
            xFract = srcCoordX[x];
            xInt = xFract >> GImgSubpixelShift;
            xFract &= GImgSubpixelMask;
            if (xInt >= srcWidth1)
                break;
            x1 = xInt * srcBpp;
            x2 = (xInt + 1) * srcBpp;
            filter(pDst3, pSrcRow1 + x1, pSrcRow1 + x2, pSrcRow2 + x1, pSrcRow2 + x2, xFract, yFract);
            pDst3 += dstBpp;
        }

        pSrcRow1 += (srcWidth - 1) * srcBpp;
        pSrcRow2 += (srcWidth - 1) * srcBpp;
        for (; x < dstWidth; x++)
        {
            xFract = srcCoordX[x] & GImgSubpixelMask;
            filter(pDst3, pSrcRow1, pSrcRow1, pSrcRow2, pSrcRow2, xFract, yFract);
            pDst3 += dstBpp;
        }

        ++iy;
        pDst2 += dstPitch;
    }
}

namespace GResizeImage_Internal
{

// FUNCTION: 0x009E1020
void BilinearRgbaToRgba(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                        const UByte *bottomRight, int x, int y)
{
    const int roundingBias = GImgSubpixelInitial;
    int rgb[4] = {roundingBias, roundingBias, roundingBias, roundingBias};

    int weight = (GImgSubpixelScale - x) * (GImgSubpixelScale - y);
    rgb[0] += weight * topLeft[0];
    rgb[1] += weight * topLeft[1];
    rgb[2] += weight * topLeft[2];
    rgb[3] += weight * topLeft[3];

    weight = x * (GImgSubpixelScale - y);
    rgb[0] += weight * topRight[0];
    rgb[1] += weight * topRight[1];
    rgb[2] += weight * topRight[2];
    rgb[3] += weight * topRight[3];

    weight = (GImgSubpixelScale - x) * y;
    rgb[0] += weight * bottomLeft[0];
    rgb[1] += weight * bottomLeft[1];
    rgb[2] += weight * bottomLeft[2];
    rgb[3] += weight * bottomLeft[3];

    weight = x * y;
    rgb[0] += weight * bottomRight[0];
    rgb[1] += weight * bottomRight[1];
    rgb[2] += weight * bottomRight[2];
    rgb[3] += weight * bottomRight[3];

    out[0] = static_cast<UByte>(rgb[0] >> GImgSubpixelShift2);
    out[1] = static_cast<UByte>(rgb[1] >> GImgSubpixelShift2);
    out[2] = static_cast<UByte>(rgb[2] >> GImgSubpixelShift2);
    out[3] = static_cast<UByte>(rgb[3] >> GImgSubpixelShift2);
}

// FUNCTION: 0x009E1130
void BilinearRgbToRgb(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                      const UByte *bottomRight, int x, int y)
{
    const int roundingBias = GImgSubpixelInitial;
    int rgb[3] = {roundingBias, roundingBias, roundingBias};

    int weight = (GImgSubpixelScale - x) * (GImgSubpixelScale - y);
    rgb[0] += weight * topLeft[0];
    rgb[1] += weight * topLeft[1];
    rgb[2] += weight * topLeft[2];

    weight = x * (GImgSubpixelScale - y);
    rgb[0] += weight * topRight[0];
    rgb[1] += weight * topRight[1];
    rgb[2] += weight * topRight[2];

    weight = (GImgSubpixelScale - x) * y;
    rgb[0] += weight * bottomLeft[0];
    rgb[1] += weight * bottomLeft[1];
    rgb[2] += weight * bottomLeft[2];

    weight = x * y;
    rgb[0] += weight * bottomRight[0];
    rgb[1] += weight * bottomRight[1];
    rgb[2] += weight * bottomRight[2];

    rgb[0] >>= GImgSubpixelShift2;
    rgb[1] >>= GImgSubpixelShift2;
    rgb[2] >>= GImgSubpixelShift2;
    out[0] = static_cast<UByte>(rgb[0]);
    out[1] = static_cast<UByte>(rgb[1]);
    out[2] = static_cast<UByte>(rgb[2]);
}

// FUNCTION: 0x009E1200
void BilinearRgbToRgba(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                       const UByte *bottomRight, int x, int y)
{
    int rgb[3] = {GImgSubpixelInitial, GImgSubpixelInitial, GImgSubpixelInitial};
    int weight = (GImgSubpixelScale - x) * (GImgSubpixelScale - y);
    rgb[0] += topLeft[0] * weight;
    rgb[1] += topLeft[1] * weight;
    rgb[2] += topLeft[2] * weight;
    weight = x * (GImgSubpixelScale - y);
    rgb[0] += topRight[0] * weight;
    rgb[1] += topRight[1] * weight;
    rgb[2] += topRight[2] * weight;
    weight = (GImgSubpixelScale - x) * y;
    rgb[0] += bottomLeft[0] * weight;
    rgb[1] += bottomLeft[1] * weight;
    rgb[2] += bottomLeft[2] * weight;
    weight = x * y;
    rgb[0] += bottomRight[0] * weight;
    rgb[1] += bottomRight[1] * weight;
    rgb[2] += bottomRight[2] * weight;
    out[0] = static_cast<UByte>(rgb[0] >> GImgSubpixelShift2);
    out[1] = static_cast<UByte>(rgb[1] >> GImgSubpixelShift2);
    out[2] = static_cast<UByte>(rgb[2] >> GImgSubpixelShift2);
    out[3] = 255;
}

// FUNCTION: 0x009E12E0
void BilinearGray(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                  const UByte *bottomRight, int x, int y)
{
    *out = static_cast<UByte>((*topRight * (GImgSubpixelScale - y) * x + *bottomLeft * (GImgSubpixelScale - x) * y +
                               *topLeft * (GImgSubpixelScale - y) * (GImgSubpixelScale - x) + GImgSubpixelInitial +
                               *bottomRight * x * y) >>
                              GImgSubpixelShift2);
}

} // namespace GResizeImage_Internal

// FUNCTION: 0x009E1350 GImageResizeFilter2x2

// FUNCTION: 0x009E15D0
void GResizeImageDispatch(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src, int srcWidth,
                          int srcHeight, int srcPitch, GResizeImageType type)
{
    using namespace GResizeImage_Internal;
    if (dstWidth > 0 && dstHeight > 0 && srcWidth > 0 && srcHeight > 0)
    {
        switch (type)
        {
        case GResizeRgbToRgb:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 3, src, srcWidth, srcHeight, srcPitch, 3,
                                  BilinearRgbToRgb);
            break;
        case GResizeRgbaToRgba:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 4, src, srcWidth, srcHeight, srcPitch, 4,
                                  BilinearRgbaToRgba);
            break;
        case GResizeRgbToRgba:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 4, src, srcWidth, srcHeight, srcPitch, 3,
                                  BilinearRgbToRgba);
            break;
        case GResizeGray:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 1, src, srcWidth, srcHeight, srcPitch, 1,
                                  BilinearGray);
            break;
        }
    }
}
