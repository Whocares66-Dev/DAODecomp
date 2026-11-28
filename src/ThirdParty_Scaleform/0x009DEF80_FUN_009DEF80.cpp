#include "GImage.h" // verified class header (tools/adopt.py)
struct ZeroState
{
    unsigned w, h, a, b, c;
    ZeroState(unsigned x, unsigned y) : w(x), h(y), a(0), b(0), c(0)
    {
    }
};

class ScaleformObject
{
  public:
    void FUN_009DD6E0(int, int, int, unsigned, unsigned);
};
class GFxGlyphRasterCache;
void __fastcall FUN_009DEF50(GFxGlyphRasterCache *);
class GFxGlyphRasterCache
{
  public:
    unsigned unk0, unk4, unk8, unkC, unk10;
    float unk14, unk18;
    char pad1c[0x2bc - 0x1c];
    GImage *unk2bc;
    unsigned unk2c0, unk2c4, unk2c8, unk2cc, unk2d0;
    char pad2d4[0x72c - 0x2d4];
    ScaleformObject unk72c;
    void Init(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
// Initializes dimensions and creates an image and associated storage.
// FUNCTION: 0x009DEF80
void GFxGlyphRasterCache::Init(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f, unsigned g)
{
    FUN_009DEF50(this);
    unsigned x = a < 64 ? 63 : a - 1, y = b < 64 ? 63 : b - 1;
    unsigned i = 0, j = 0;
    while (x)
    {
        ++i;
        x >>= 1;
    }
    while (y)
    {
        ++j;
        y >>= 1;
    }
    if (c > 32)
        c = 32;
    unsigned w = 1 << i, h = 1 << j;
    unk0 = w;
    unk4 = h;
    unk8 = c;
    unkC = d;
    unk10 = e;
    unk14 = 1.0f / (float)w;
    unk18 = 1.0f / (float)h;
    GImage *p = new GImage(GImageBase::Image_A_8, (f + 3) & ~3, g);
    if (unk2bc)
        unk2bc->Release();
    unk2bc = p;
    *(ZeroState *)&unk2c0 = ZeroState(f, g);
    unk72c.FUN_009DD6E0(0, c, a, b, d);
}
