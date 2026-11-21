#include <string.h>
extern "C" unsigned short __cdecl _towlower(int);
// Compares a bounded wide string with a narrow string without case.
// FUNCTION: 0x00985880
int __cdecl FUN_00985880(const wchar_t* a, const char* b, int n) {

    if (n) {
        volatile int length = n;
        const char* original = b;
        unsigned int x, y;
        do {
            x = _towlower(*a++);
            y = _towlower(*b++);
            --n;
            if (!n || !x) break;
            if (x != y) return x-y;
        } while (*b);
        if (x == y && (n || *b)) return length - (int)strlen(original);
        return x-y;
    }
    return -(int)strlen(b);
}


