typedef unsigned char Byte;
extern unsigned char DAT_00B4CC8C[];
// Copies a variable-length record from paged storage.
// FUNCTION: 0x0095E230
unsigned __fastcall FUN_0095E230(unsigned char**** self, void*, unsigned pos, unsigned char* out)
{
    Byte* begin = out;
    *begin++ = (*self)[3][pos >> 12][pos & 0xfff];
    unsigned count = DAT_00B4CC8C[begin[-1] & 15];
    unsigned remaining = count;
    ++pos;
    ++out;
    while (remaining > 0) {
        *out++ = (*self)[3][pos >> 12][pos & 0xfff];
        ++pos;
        --remaining;
    }
    return count + 1;
}
