// Encodes a code point into a byte buffer and advances its offset.
// FUNCTION: 0x0090EA90
void __stdcall FUN_0090EA90(unsigned char* out, unsigned int* pos, unsigned int c)
{
    if (c <= 0x7f) {
        out[(*pos)++] = (unsigned char)c;
    } else if (c <= 0x7ff) {
        out[(*pos)++] = (unsigned char)(c >> 6) | 0xc0;
        out[(*pos)++] = (unsigned char)(c & 0x3f) | 0x80;
    } else if (c <= 0xffff) {
        out[(*pos)++] = (unsigned char)(c >> 12) | 0xe0;
        out[(*pos)++] = (unsigned char)((c >> 6) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)(c & 0x3f) | 0x80;
    } else if (c <= 0x1fffff) {
        out[(*pos)++] = (unsigned char)(c >> 18) | 0xf0;
        out[(*pos)++] = (unsigned char)((c >> 12) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 6) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)(c & 0x3f) | 0x80;
    } else if (c <= 0x3ffffff) {
        out[(*pos)++] = (unsigned char)(c >> 24) | 0xf8;
        out[(*pos)++] = (unsigned char)((c >> 18) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 12) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 6) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)(c & 0x3f) | 0x80;
    } else if (c <= 0x7fffffff) {
        out[(*pos)++] = (unsigned char)(c >> 30) | 0xfc;
        out[(*pos)++] = (unsigned char)((c >> 24) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 18) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 12) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)((c >> 6) & 0x3f) | 0x80;
        out[(*pos)++] = (unsigned char)(c & 0x3f) | 0x80;
    }
}

