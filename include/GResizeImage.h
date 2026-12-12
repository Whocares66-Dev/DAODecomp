#pragma once

#include "gfx/GResizeImage.h"

enum GResizeImageType
{
    GResizeRgbToRgb,
    GResizeRgbaToRgba,
    GResizeRgbToRgba,
    GResizeGray,
};

void GResizeImageDispatch(UByte *dst, int dstWidth, int dstHeight, int dstPitch, const UByte *src, int srcWidth,
                          int srcHeight, int srcPitch, GResizeImageType type); // 0x009E15D0
