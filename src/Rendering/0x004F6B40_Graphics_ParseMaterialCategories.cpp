#include <wchar.h>
#include <stddef.h>

extern "C" void* __cdecl memcpy(void* dst, const void* src, size_t count);
extern "C" wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

class Graphics {
public:
    static unsigned long long ParseMaterialCategory(const wchar_t* token);
    static unsigned long long ParseMaterialCategories(const wchar_t* list);
};

// FUNCTION: 0x004F6B40
unsigned long long __cdecl Graphics::ParseMaterialCategories(const wchar_t* list)
{
    static wchar_t s_buffer[512];
    union { unsigned long long q; struct { unsigned lo, hi; } p; } r;
    r.p.lo = 0;
    r.p.hi = 0;
    int n = wcslen(list);
    if ((unsigned)n >= 0x200)
        n = 0x1ff;
    memcpy(s_buffer, list, n * 2);
    s_buffer[n] = 0;
    wchar_t* tok = wcstok(s_buffer, L", ");
    while (tok != 0) {
        unsigned long long v = ParseMaterialCategory(tok);
        r.p.lo |= (unsigned)v;
        r.p.hi |= (unsigned)(v >> 32);
        tok = wcstok(0, L", ");
    }
    return r.q;
}
