#include <string.h>
extern "C" unsigned short __cdecl _towlower(int);
// Compares lowercased bytes with a length limit.
// FUNCTION: 0x00985740
int FUN_00985740(const char* a, const char* b, int n)
{
    if (n) {
        int length = n;
        const char* original = b;
        const char* p = a;
        unsigned int x, y;
        do {
            x = _towlower(*p++);
            y = _towlower(*b++);
            --n;
            if (!n || !x) break;
            if (x != y) return x-y;
        } while (*b);
        if (x == y && (n || *b)) return length - strlen(original);
        return x-y;
    }
    return -(int)strlen(b);
}

