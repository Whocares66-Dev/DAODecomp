#include <intrin.h>
#include "GFxGlyphRasterCache/TextureEventHandler.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
struct ScaleformSettings00947160;
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
struct State9E1B70
{
    State9E1B70();
};
void *__fastcall FUN_009DC6F0(unsigned char *, float, float, float);
struct Stub9DEEE0
{
    Stub9DEEE0 *FUN_009DEEE0();
};
// Initializes cache entries and related state.
// FUNCTION: 0x009DFD10
GFxGlyphRasterCache::GFxGlyphRasterCache()
{
    int *self = (int *)this;
    ((float *)self)[5] = 0.0f;
    ((float *)self)[6] = 0.0f;
    ((volatile int &)self[0]) = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[7] = 0;
    self[8] = 0;
    self[9] = 0;
    self[10] = 0;
    _ReadWriteBarrier();
    self[11] = 0x40;
    self[12] = 0;
    self[13] = 0;
    self[14] = 0;
    int n = 31;
    int *p = self + 18;
    do
    {
        ((GFxGlyphRasterCache::TextureEventHandler *)(p - 2))
            ->GFxGlyphRasterCache::TextureEventHandler::TextureEventHandler();
        p[-1] = 0;
        p[0] = -1;
        p += 5;
        --n;
    } while (n >= 0);
    int *q = self;
    q[0xaf] = 0;
    q[0xb0] = 0;
    q[0xb1] = 0;
    q[0xb2] = 0;
    q[0xb3] = 0;
    q[0xb4] = 0;
    q[0xb5] = 0;
    q[0xb6] = 0;
    q[0xb7] = 0;
    q[0xb8] = 0;
    _ReadWriteBarrier();
    q[0xb9] = 0;
    q[0xba] = 0;
    q[0xbb] = 0;
    FUN_00947160((ScaleformSettings00947160 *)(q + 0xbc));
    ((State9E1B70 *)(q + 0xd0))->State9E1B70::State9E1B70();
    FUN_009DC6F0((unsigned char *)(q + 0xec), 0.5f, 0.22222222f, 0.05263158f);
    q[0x1ac] = 0x400;
    q[0x1ad] = 0;
    q[0x1ae] = 0;
    q[0x1af] = 0;
    q[0x1b0] = 0;
    q[0x1b1] = 0x40;
    q[0x1b2] = 0;
    q[0x1b3] = 0;
    q[0x1b4] = 0;
    q[0x1b5] = 0;
    q[0x1b6] = 0x40;
    q[0x1b7] = 0;
    q[0x1b8] = 0;
    q[0x1b9] = 0;
    q[0x1ba] = 0;
    q[0x1bb] = 0;
    q[0x1bc] = 0;
    q[0x1bd] = 0;
    q[0x1be] = 0x40;
    q[0x1bf] = 0;
    q[0x1c0] = 0;
    q[0x1c1] = 0;
    _ReadWriteBarrier();
    q[0x1c2] = 0;
    q[0x1c3] = 0;
    q[0x1c4] = 0;
    ((Stub9DEEE0 *)(q + 0x1cb))->FUN_009DEEE0();
    for (int k = 0; k < 32; k++)
    {
        q[0xf + k * 5] = 0;
        q[0x13 + k * 5] = 0;
    }
}
