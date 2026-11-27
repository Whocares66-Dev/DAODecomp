// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GImage.h"
#include "gfx/GTLTypes.h"
#include <string.h>

extern UInt16 DAT_00c16f20[256];

static inline void UndoAlphaChannel(UByte* pixel, UByte alpha)
{
    UInt inv = DAT_00c16f20[alpha];
    pixel[0] = UByte((inv * ((pixel[0] <= alpha) ? pixel[0] : alpha)) >> 8);
    pixel[1] = UByte((inv * ((pixel[1] <= alpha) ? pixel[1] : alpha)) >> 8);
    pixel[2] = UByte((inv * ((pixel[2] <= alpha) ? pixel[2] : alpha)) >> 8);
}

// FUNCTION: 0x00911C10
void GFx_UndoAlphaPremultiply(GImage* pimage)
{
    if (pimage->Format != GImage::Image_ARGB_8888)
        return;

    UInt x, y;
    UInt stride = pimage->Width * 4 + 8;

    GTL::garray<UByte> scratch;
    scratch.resize((pimage->Height + 2) * stride);
    if (scratch.size() == 0)
        return;

    memset(&scratch[0], 0, stride);
    memset(&scratch[(pimage->Height + 1) * stride], 0, stride);

    for (y = 0; y < pimage->Height; ++y)
    {
        UByte* dstRow = &scratch[(y + 1) * stride];
        memcpy(dstRow + 4, pimage->GetScanline(y), pimage->Width * 4);
        dstRow[0] = dstRow[1] = dstRow[2] = dstRow[3] = 0;
        dstRow += stride - 4;
        dstRow[0] = dstRow[1] = dstRow[2] = dstRow[3] = 0;
    }

    for (y = 0; y < pimage->Height; ++y)
    {
        UByte* imgRow = pimage->GetScanline(y);
        const UByte* srcRow = &scratch[(y + 1) * stride];
        for (x = 0; x < pimage->Width; ++x)
        {
            const UByte* c = srcRow + x * 4 + 4;
            UByte* out = imgRow + x * 4;

            if (out[3] < 16)
            {
                const UByte* tl = c - stride - 4;
                const UByte* tm = c - stride;
                const UByte* tr = c - stride + 4;
                const UByte* ml = c - 4;
                const UByte* mr = c + 4;
                const UByte* bl = c + stride - 4;
                const UByte* bm = c + stride;
                const UByte* br = c + stride + 4;

                UInt alphaSum = UInt(tl[3]) + tm[3] + tr[3] + ml[3] + c[3] + mr[3] + bl[3] + bm[3] + br[3];
                if (alphaSum)
                {
                    UInt r = ((tl[0] + tm[0] + tr[0] + ml[0] + c[0] + mr[0] + bl[0] + bm[0] + br[0]) << 8) / alphaSum;
                    UInt g = ((tl[1] + tm[1] + tr[1] + ml[1] + c[1] + mr[1] + bl[1] + bm[1] + br[1]) << 8) / alphaSum;
                    UInt b = ((tl[2] + tm[2] + tr[2] + ml[2] + c[2] + mr[2] + bl[2] + bm[2] + br[2]) << 8) / alphaSum;
                    out[0] = UByte((r <= 255) ? r : 255);
                    out[1] = UByte((g <= 255) ? g : 255);
                    out[2] = UByte((b <= 255) ? b : 255);
                }
            }
            else
            {
                UndoAlphaChannel(out, out[3]);
            }
        }
    }
}
