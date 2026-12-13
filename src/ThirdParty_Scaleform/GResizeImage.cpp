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

static inline void AddWeightedRgb(int *rgb, const UByte *pixel, int weight)
{
    rgb[0] += weight * pixel[0];
    rgb[1] += weight * pixel[1];
    rgb[2] += weight * pixel[2];
}

static inline void StoreBilinearRgb(UByte *out, const int *rgb)
{
    const int red = rgb[0] >> GImgSubpixelShift2;
    const int green = rgb[1] >> GImgSubpixelShift2;
    const int blue = rgb[2] >> GImgSubpixelShift2;
    out[0] = static_cast<UByte>(red);
    out[1] = static_cast<UByte>(green);
    out[2] = static_cast<UByte>(blue);
}

// FUNCTION: 0x009E1020
void BilinearRgbaToRgba(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                        const UByte *bottomRight, int x, int y)
{
    const int roundingBias = GImgSubpixelInitial;
    int rgb[4] = {roundingBias, roundingBias, roundingBias, roundingBias};

    int weight = (GImgSubpixelScale - x) * (GImgSubpixelScale - y);
    AddWeightedRgb(rgb, topLeft, weight);
    rgb[3] += weight * topLeft[3];

    weight = x * (GImgSubpixelScale - y);
    AddWeightedRgb(rgb, topRight, weight);
    rgb[3] += weight * topRight[3];

    weight = (GImgSubpixelScale - x) * y;
    AddWeightedRgb(rgb, bottomLeft, weight);
    rgb[3] += weight * bottomLeft[3];

    weight = x * y;
    AddWeightedRgb(rgb, bottomRight, weight);
    rgb[3] += weight * bottomRight[3];

    StoreBilinearRgb(out, rgb);
    out[3] = static_cast<UByte>(rgb[3] >> GImgSubpixelShift2);
}

// FUNCTION: 0x009E1130
void BilinearRgbToRgb(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                      const UByte *bottomRight, int x, int y)
{
    const int roundingBias = GImgSubpixelInitial;
    int rgb[3] = {roundingBias, roundingBias, roundingBias};

    AddWeightedRgb(rgb, topLeft, (GImgSubpixelScale - x) * (GImgSubpixelScale - y));
    AddWeightedRgb(rgb, topRight, x * (GImgSubpixelScale - y));
    AddWeightedRgb(rgb, bottomLeft, (GImgSubpixelScale - x) * y);
    AddWeightedRgb(rgb, bottomRight, x * y);

    StoreBilinearRgb(out, rgb);
}

// FUNCTION: 0x009E1200
void BilinearRgbToRgba(UByte *out, const UByte *topLeft, const UByte *topRight, const UByte *bottomLeft,
                       const UByte *bottomRight, int x, int y)
{
    const int roundingBias = GImgSubpixelInitial;
    int rgb[3] = {roundingBias, roundingBias, roundingBias};

    AddWeightedRgb(rgb, topLeft, (GImgSubpixelScale - x) * (GImgSubpixelScale - y));
    AddWeightedRgb(rgb, topRight, x * (GImgSubpixelScale - y));
    AddWeightedRgb(rgb, bottomLeft, (GImgSubpixelScale - x) * y);
    AddWeightedRgb(rgb, bottomRight, x * y);

    StoreBilinearRgb(out, rgb);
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
