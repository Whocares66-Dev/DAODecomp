#pragma once

#include "lgLcdBitmapHeader.h"

struct lgLcdBitmap160x43x1 {
    lgLcdBitmapHeader hdr;
    BYTE pixels[160 * 43];
};
