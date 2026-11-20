typedef unsigned short wint_t;
extern "C" wint_t __cdecl _towlower(int);
// Compares two bounded strings without case sensitivity.
// FUNCTION: 0x00986580
int FUN_00986580(const char* a, int alen, const char* b, int blen)
{
    if (alen) {
        const char* p = a; const char* q = b;
        int originalB = blen, originalA = alen;
        unsigned int x, y;
        do {
            x = _towlower(*p++);
            y = _towlower(*q++);
            --alen;
            if (!alen || !x) break;
            if (x != y) return x - y;
        } while (--blen);
        if (x == y && (alen != 0 || blen != 0)) return originalA - originalB;
        return x - y;
    }
    return -blen;
}

