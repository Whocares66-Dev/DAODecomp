#include <intrin.h>

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    int pad4[3];
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GImageBase {
public:
    int format, width, height, pitch;
    unsigned char* data;

    __forceinline unsigned char* Scanline(unsigned row) const {
        return data + pitch * row;
    }
};

class GImage : public GRefCountBase<GImage>, public GImageBase {};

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
            const unsigned char* src = image->Scanline(y);
            unsigned char* out = left + dst->Scanline(top + y);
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

