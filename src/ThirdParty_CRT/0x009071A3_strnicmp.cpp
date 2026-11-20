extern int DAT_00C3EEE0;
extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int __cdecl _strnicmp_l(const char*, const char*, unsigned int, void*);
extern "C" int __cdecl __ascii_strnicmp(const char*, const char*, unsigned int);
#pragma optimize("s", on)
// FUNCTION: 0x009071A3
int __cdecl _strnicmp(const char* a, const char* b, unsigned int n) {
    register int zero = 0;
    if (DAT_00C3EEE0 == zero) {
        if (!a) { *_errno() = 22; _invalid_parameter(0, 0, 0, 0, 0); return 0x7fffffff; }
        if (!b) { *_errno() = 22; _invalid_parameter(0, 0, 0, 0, 0); return 0x7fffffff; }
        if (n > 0x7fffffff) { *_errno() = 22; _invalid_parameter(0, 0, 0, 0, 0); return 0x7fffffff; }
        return __ascii_strnicmp(a, b, n);
    }
    return _strnicmp_l(a, b, n, (void*)zero);
}
