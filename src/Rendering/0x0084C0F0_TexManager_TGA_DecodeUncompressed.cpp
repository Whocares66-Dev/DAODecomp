#include <string.h>

void* __cdecl operator_new(unsigned int size);

struct TGAHdr {
    int pad0[3];
    unsigned short width;
    unsigned short height;
    unsigned char bpp;
    unsigned char desc;
};
struct TGAFmt {
    int srcBpp;
    int dstBpp;
};

namespace TexManager {
struct TGA {
    static bool __cdecl IsRLETrueColor(const void* header);
    static void* __cdecl DecodeUncompressed(const void* pixels, const TGAHdr* header, const TGAFmt* format);
};
}

// FUNCTION: 0x0084C0F0
namespace TexManager {
void* __cdecl TGA::DecodeUncompressed(const void* pixels, const TGAHdr* header, const TGAFmt* format)
{
    unsigned row, col, srow, w, ht, srcBpp, dstBpp;
    unsigned char* d;
    const unsigned char* s;
    unsigned size = header->width * header->height * format->dstBpp;
    unsigned pad = format->dstBpp - format->srcBpp;
    bool flip = (header->desc & 0x20) == 0;
    unsigned char* dst = (unsigned char*)operator_new(size);
    if (pad == 0 && !flip) {
        memcpy(dst, pixels, header->width * header->height * format->srcBpp);
        return dst;
    }
    d = dst;
    srcBpp = format->srcBpp;
    dstBpp = format->dstBpp;
    w = header->width;
    ht = header->height;
    for (row = 0; row < ht; ++row) {
        srow = flip ? (ht - row - 1) : row;
        s = (const unsigned char*)pixels + w * srow * srcBpp;
        for (col = 0; col < header->width; ++col) {
            memcpy(d, s, srcBpp);
            if (pad > 0) {
                memset(srcBpp + d,0xff, pad);
            }
            d += dstBpp;
            s += srcBpp;
        }
    }
    return dst;
}
}
