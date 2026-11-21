namespace DirtySDK {
// FUNCTION: 0x004446E0
unsigned char* TagFieldSplit(unsigned char* input, unsigned char* output, int size) {
    unsigned char* p = input;
    if (!p || !*p) return 0;
    if (*p == '"') {
        ++p;
        while (*p && *p != '"') ++p;

    }
    while (*p && *p != '=') ++p;
    if (!*p) return 0;
    unsigned char* end = p;
    while (p != input && *p > ' ') --p;
    if (*p <= ' ') ++p;
    if (size > 0 && output) {
        while (p < end && size > 1) {
            *output++ = *p++;
            --size;
        }
        *output = 0;
    }
    return end + 1;
}
}
