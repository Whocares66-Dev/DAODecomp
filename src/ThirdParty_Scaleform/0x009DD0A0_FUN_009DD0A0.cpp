#include "GRefCountBaseImpl.h"
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

// GImage.h carries a compact base declaration with its padding in GRefCountBase.
#define GRefCountBaseImpl GImageRefCountBaseImpl
#include "GImage.h"
#undef GRefCountBaseImpl

__forceinline unsigned char* Scanline(const GImageBase& image, unsigned row) {
    return static_cast<unsigned char*>(image.unk20) + image.unk1C * row;
}

// The cache passes this to 0x009DC960, which stores it in its TextureEventHandler.
class GFxGlyphRasterCache {
public:
    int pad0[0xb5];
    GImage* image;
    void FUN_009DD0A0(GImage* dst, int left, int top, unsigned width, unsigned height);
};

// Attenuates each destination pixel by the inverse coverage in the cached image.
// FUNCTION: 0x009DD0A0
void GFxGlyphRasterCache::FUN_009DD0A0(GImage* dst, int left, int top, unsigned width, unsigned height) {
    if (!image)
        return;

    unsigned y = 0;
    if (height > 0) {
        unsigned remaining = width;
        do {
            const unsigned char* src = Scanline(*reinterpret_cast<const GImageBase*>(&image->unk10), y);
            unsigned char* out = left + Scanline(*reinterpret_cast<const GImageBase*>(&dst->unk10), top + y);
            if (remaining > 0) {
                for (unsigned x = 0; x < remaining; ++x) {
                    unsigned inverse = 255u - *src;
                    _ReadBarrier();
                    unsigned pixel = *out;
                    *out = static_cast<unsigned char>((inverse * pixel + 255u) >> 8);
                    ++src;
                    ++out;
                }
                remaining = static_cast<volatile unsigned&>(width);
            }
            ++y;
        } while (y < height);
    }
}
