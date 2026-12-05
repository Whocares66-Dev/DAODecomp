// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTypes.h"
#include "gfx/GMemory.h"
#include "gfx/GResizeImage.h"

typedef void (*GImageFilterBilinearFunc)(UByte *pDst, const UByte *pSrc1, const UByte *pSrc2, const UByte *pSrc3,
                                         const UByte *pSrc4, int xFract, int yFract);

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

void FUN_009E15D0(UByte *, int, int, int, const UByte *, int, int, int, unsigned);

// FUNCTION: 0x00979100
void __stdcall ResampleImage(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src, int srcWidth,
                             int srcHeight, int srcPitch, int type)
{
    switch (type)
    {
    case 0:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 0);
        break;
    case 1:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 1);
        break;
    case 2:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 2);
        break;
    case 3:
        FUN_009E15D0(dst, dstWidth, dstHeight, dstPitch, src, srcWidth, srcHeight, srcPitch, 3);
        break;
    }
}

namespace GResizeImage_Internal
{

// From src/ThirdParty_Scaleform/0x009E1020_FUN_009E1020.cpp
// FUNCTION: 0x009E1020
void FUN_009E1020(unsigned char *out, const unsigned char *topLeft, const unsigned char *topRight,
                  const unsigned char *bottomLeft, const unsigned char *bottomRight, int x, int y)
{
    const int roundingBias = 1 << 15;
    int rgb[4] = {roundingBias, roundingBias, roundingBias, roundingBias};

    int weight = (256 - x) * (256 - y);
    rgb[0] += weight * topLeft[0];
    rgb[1] += weight * topLeft[1];
    rgb[2] += weight * topLeft[2];
    rgb[3] += weight * topLeft[3];

    weight = x * (256 - y);
    rgb[0] += weight * topRight[0];
    rgb[1] += weight * topRight[1];
    rgb[2] += weight * topRight[2];
    rgb[3] += weight * topRight[3];

    weight = (256 - x) * y;
    rgb[0] += weight * bottomLeft[0];
    rgb[1] += weight * bottomLeft[1];
    rgb[2] += weight * bottomLeft[2];
    rgb[3] += weight * bottomLeft[3];

    weight = x * y;
    rgb[0] += weight * bottomRight[0];
    rgb[1] += weight * bottomRight[1];
    rgb[2] += weight * bottomRight[2];
    rgb[3] += weight * bottomRight[3];

    out[0] = static_cast<unsigned char>(rgb[0] >> 16);
    out[1] = static_cast<unsigned char>(rgb[1] >> 16);
    out[2] = static_cast<unsigned char>(rgb[2] >> 16);
    out[3] = static_cast<unsigned char>(rgb[3] >> 16);
}

// From src/ThirdParty_Scaleform/0x009E1130_FUN_009E1130.cpp
// FUNCTION: 0x009E1130
void FUN_009E1130(unsigned char *out, const unsigned char *topLeft, const unsigned char *topRight,
                  const unsigned char *bottomLeft, const unsigned char *bottomRight, int x, int y)
{
    const int roundingBias = 1 << 15;
    int rgb[3] = {roundingBias, roundingBias, roundingBias};

    int weight = (256 - x) * (256 - y);
    rgb[0] += weight * topLeft[0];
    rgb[1] += weight * topLeft[1];
    rgb[2] += weight * topLeft[2];

    weight = x * (256 - y);
    rgb[0] += weight * topRight[0];
    rgb[1] += weight * topRight[1];
    rgb[2] += weight * topRight[2];

    weight = (256 - x) * y;
    rgb[0] += weight * bottomLeft[0];
    rgb[1] += weight * bottomLeft[1];
    rgb[2] += weight * bottomLeft[2];

    weight = x * y;
    rgb[0] += weight * bottomRight[0];
    rgb[1] += weight * bottomRight[1];
    rgb[2] += weight * bottomRight[2];

    rgb[0] >>= 16;
    rgb[1] >>= 16;
    rgb[2] >>= 16;
    out[0] = static_cast<unsigned char>(rgb[0]);
    out[1] = static_cast<unsigned char>(rgb[1]);
    out[2] = static_cast<unsigned char>(rgb[2]);
}

// From src/ThirdParty_Scaleform/0x009E1200_FUN_009E1200.cpp
// FUNCTION: 0x009E1200
void FUN_009E1200(unsigned char *out, const unsigned char *a, const unsigned char *b, const unsigned char *c,
                  const unsigned char *d, int x, int y)
{
    int v[3] = {32768, 32768, 32768};
    int weight = (256 - x) * (256 - y);
    v[0] += a[0] * weight;
    v[1] += a[1] * weight;
    v[2] += a[2] * weight;
    weight = x * (256 - y);
    v[0] += b[0] * weight;
    v[1] += b[1] * weight;
    v[2] += b[2] * weight;
    weight = (256 - x) * y;
    v[0] += c[0] * weight;
    v[1] += c[1] * weight;
    v[2] += c[2] * weight;
    weight = x * y;
    v[0] += d[0] * weight;
    v[1] += d[1] * weight;
    v[2] += d[2] * weight;
    out[0] = static_cast<unsigned char>(v[0] >> 16);
    out[1] = static_cast<unsigned char>(v[1] >> 16);
    out[2] = static_cast<unsigned char>(v[2] >> 16);
    out[3] = 255;
}

// From src/ThirdParty_Scaleform/0x009E12E0_FUN_009E12E0.cpp
// FUNCTION: 0x009E12E0
void FUN_009E12E0(unsigned char *out, const unsigned char *p2, const unsigned char *p3, const unsigned char *p4,
                  const unsigned char *p5, int a6, int a7)
{
    *out = (char)((*p3 * (0x100 - a7) * a6 + *p4 * (0x100 - a6) * a7 + *p2 * (0x100 - a7) * (0x100 - a6) + 0x8000 +
                   *p5 * a6 * a7) >>
                  0x10);
}

} // namespace GResizeImage_Internal

// FUNCTION: 0x009E1350 GImageResizeFilter2x2
template void GImageResizeFilter2x2<GImageFilterBilinearFunc>(UByte *, int, int, int, int, const UByte *, int, int, int,
                                                              int, GImageFilterBilinearFunc);

// FUNCTION: 0x009E15D0
void FUN_009E15D0(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src, int srcWidth, int srcHeight,
                  int srcPitch, unsigned type)
{
    using namespace GResizeImage_Internal;
    if (dstWidth > 0 && dstHeight > 0 && srcWidth > 0 && srcHeight > 0)
    {
        switch (type)
        {
        case 0:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 3, src, srcWidth, srcHeight, srcPitch, 3,
                                  FUN_009E1130);
            break;
        case 1:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 4, src, srcWidth, srcHeight, srcPitch, 4,
                                  FUN_009E1020);
            break;
        case 2:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 4, src, srcWidth, srcHeight, srcPitch, 3,
                                  FUN_009E1200);
            break;
        case 3:
            GImageResizeFilter2x2(dst, dstWidth, dstHeight, dstPitch, 1, src, srcWidth, srcHeight, srcPitch, 1,
                                  FUN_009E12E0);
            break;
        }
    }
}
