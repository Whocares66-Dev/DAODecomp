// Candidate for 0x00444640 DirtySDK::TagFieldSetBinary. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace DirtySDK {
unsigned char* TagFieldReserve(unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned char DAT_00ae5b40[];
extern int g_tagFieldSeparatorEnabled;
extern unsigned char g_tagFieldSeparator;
// FUNCTION: 0x00444640
int TagFieldSetBinary(unsigned int tag, unsigned int ignored, unsigned int separator,
                      unsigned char* bytes, int count) {
    unsigned int savedBytes = (unsigned int)bytes;
    if (count < 0) return -1;
    unsigned char* out = TagFieldReserve(tag, ignored, separator, count * 2 + 1);
    if (out == 0) return -1;
    *out++ = '$';
    while (count > 0) {
        *out++ = DAT_00ae5b40[*(unsigned char*)savedBytes >> 4];
        *out++ = DAT_00ae5b40[*(unsigned char*)savedBytes & 0xf];
        ++savedBytes;
        --count;
    }
    if (g_tagFieldSeparatorEnabled && separator) *out++ = g_tagFieldSeparator;
    *out = 0;
    return (int)out - (int)tag;
}
}
