#include <stddef.h>
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct RCPtr { char* data; void FUN_0090F6E0(const char*); };
// Formats an integer in the requested radix and assigns the result.
// FUNCTION: 0x009B2B50
char* __cdecl FUN_009B2B50(unsigned value, RCPtr* result, int radix) {
    char buffer[129];
    char* text = buffer;
    switch (radix) {
    case 2: {
        unsigned mask = 1;
        char* p = buffer + 128;
        *p = 0;
        text = 0;
        for (int i = 32; i; --i) {
            --p;
            if (value & mask) { *p = '1'; text = p; }
            else *p = '0';
            if (!(mask <<= 1)) mask = 1;
        }
        if (!text) text = buffer + 127;
        break;
    }
    case 8: FUN_0090B0D0(buffer, 129, "%o", value); break;
    case 16: FUN_0090B0D0(buffer, 129, "%x", value); break;
    default: FUN_0090B0D0(text, 129, "%d", value); break;
    }
    result->FUN_0090F6E0(text);
    return result->data + 12;
}



