struct Out {
    char pad0[0x20];
    float f20, f24, f28, f2c;
    char pad30[0x20];
    float f50, f54, f58, f5c;
    char pad60[0x40];
    float fa0, fa4, fa8, fac, fb0, fb4;
    char padb8[0x1c];
    bool bd4;
    bool bd5;
    char padd6[2];
    bool bd8;
    char padd9;
    bool bda;
};

// Computes scaled offsets from a rect and fills a quad/slot record.
// FUNCTION: 0x009ECDC0
void __stdcall FUN_009ECDC0(const float* a, const float* b, const float* c, Out* o)
{
    float y = (b[1] - a[1]) / a[2];
    float x = (a[0] - b[0]) / a[2];
    o->f20 = c[0] * y;
    o->f24 = c[0] * x;
    o->f50 = c[1] * y;
    o->f54 = c[1] * x;
    o->f28 = c[3] * y;
    o->f2c = c[3] * x;
    o->f58 = c[4] * y;
    o->f5c = c[4] * x;
    o->fa0 = a[0] - o->f28;
    o->fa4 = a[1] - o->f2c;
    o->fa8 = a[0] + o->f58;
    o->fac = o->f5c + a[1];
    o->fb0 = c[3];
    o->fb4 = c[4];
    o->bda = false;
    o->bd8 = false;
    o->bd5 = false;
    o->bd4 = false;
}
