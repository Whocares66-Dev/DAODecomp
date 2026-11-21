// Computes an aligned address following a variable-length record.
// FUNCTION: 0x009AF320
unsigned __fastcall FUN_009AF320(unsigned* p)
{
    bool flag = ((*p >> 31) & 1) != 0;
    unsigned char* base = (unsigned char*)p + 0x1e;
    if (!flag) base = (unsigned char*)p + 0x2a;
    unsigned count = (flag & ~0x100) ? *((unsigned char*)p + 0x1c) : p[1];
    return ((unsigned)(base + count * 8) + 3) & ~3u;
}
