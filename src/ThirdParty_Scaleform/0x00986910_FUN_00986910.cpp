#include <wctype.h>
extern "C" wint_t __cdecl _towlower(wint_t);
// Compares two bounded wide strings without regard to case.
// FUNCTION: 0x00986910
int FUN_00986910(const wchar_t* a, int n, const wchar_t* b, int m)
{
    if (n) {
    int originalM = m;
    int originalN = n;
    unsigned x, y;
    do {
        x = _towlower(*a++);
        y = _towlower(*b++);
        --n;
        if (!n || !x) break;
        if (x != y) return x - y;
    } while (--m);
    if (x == y && (n != 0 || m != 0)) return originalN - originalM;
    return x - y;
}



    return -m;
}


