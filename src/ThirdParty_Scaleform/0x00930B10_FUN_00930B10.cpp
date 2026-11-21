#include <ctype.h>
class RCPtr { public: void FUN_0090F970(const char*); };
// Decodes percent escapes and appends the resulting text in chunks.
// FUNCTION: 0x00930B10
void FUN_00930B10(unsigned char* input, int length, RCPtr* output)
{
    unsigned char* end = input + length;
    char buffer[100];
    char* p = buffer;
    while (input < end) {
        int c = *input++;
        if (p + 1 >= buffer + 99) {
            *p = 0;
            output->FUN_0090F970(buffer);
            p = buffer;
        }
        if (c == '%') {
            int hi = toupper(*input++);
            int lo = toupper(*input++);
            hi = hi - '0' > 9 ? hi - '7' : hi - '0';
            lo = lo - '0' > 9 ? lo - '7' : lo - '0';
            if (hi < 16 && lo < 16) {
                *p++ = (char)((hi << 4) + lo);
            }
        } else {
            *p++ = c;
        }
    }
    *p = 0;
    output->FUN_0090F970(buffer);
}

