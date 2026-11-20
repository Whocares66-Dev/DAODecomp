// Candidate for 0x009E12E0 FUN_009E12E0. Check: python tools/daocheck.py <this file>

// Blends four bytes by two weights a6, a7 (0..256), rounds, and stores the high byte to *out.
// FUNCTION: 0x009E12E0
void FUN_009E12E0(unsigned char* out, unsigned char* p2, unsigned char* p3, unsigned char* p4, unsigned char* p5, int a6, int a7)
{
    *out = (char)((*p3 * (0x100 - a7) * a6 +
                   *p4 * (0x100 - a6) * a7 +
                   *p2 * (0x100 - a7) * (0x100 - a6) + 0x8000 +
                   *p5 * a6 * a7) >> 0x10);
}
