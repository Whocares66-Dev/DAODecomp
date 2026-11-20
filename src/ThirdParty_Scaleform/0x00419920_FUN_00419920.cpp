// Candidate for 0x00419920 FUN_00419920. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x00419920
unsigned char __fastcall FUN_00419920(unsigned int v)
{
    int r = 0;
    if (v == 0) {
        return 0;
    }
    if ((v & 0xffffff) == 0) {
        v >>= 24;
        r = 0x18;
    } else {
        unsigned int w = v & 0xffff;
        if (w == 0) {
            v >>= 16;
            r = w + 0x10;
        } else if ((unsigned char)v == 0) {
            v >>= 8;
            r = 8;
        }
    }
    while ((v & 1) == 0) {
        ++r;
        v >>= 1;
    }
    return (unsigned char)r;
}
