extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" int DAT_00C3EEE0;
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int __cdecl _wcsicmp_l(const wchar_t*, const wchar_t*, void*);
__forceinline unsigned short ascii_lower(unsigned short c) { if (c < 65) return c; _ReadWriteBarrier(); if (c > 90) return c; return c + 32; }
#pragma optimize("s", on)
// FUNCTION: 0x008E687B
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2)
{
    if (DAT_00C3EEE0 == 0) {
        if (!string1) {
            *_errno() = 22;
            _invalid_parameter(0, 0, 0, 0, 0);
            return 0x7fffffff;
        }
        if (!string2) {
            *_errno() = 22;
            _invalid_parameter(0, 0, 0, 0, 0);
            return 0x7fffffff;
        }
        wchar_t c1, c2;
        do {
            c1 = ascii_lower(*string1);
            c2 = ascii_lower(*string2);
            ++string1;
            ++string2;
        } while (c1 && c1 == c2);
        return (unsigned short)c1 - (unsigned short)c2;
    }
    return _wcsicmp_l(string1, string2, 0);
}







