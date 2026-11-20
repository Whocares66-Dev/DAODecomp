void __stdcall FUN_0090EA90(char*, int*, unsigned int);
// Converts a sequence of wide characters into a terminated byte string.
// FUNCTION: 0x0090EC30
void __stdcall FUN_0090EC30(char* dst, const unsigned short* src, int count)
{
    int pos = 0;
    int i = 0;
    if (count != -1) {
        for (; i < count; ++i) {
            if (!src[i]) break;
            FUN_0090EA90(dst, &pos, src[i]);
        }
    } else {
        while (src[i]) {
            FUN_0090EA90(dst, &pos, src[i]);
            ++i;
        }
    }
    dst[pos] = 0;
}
