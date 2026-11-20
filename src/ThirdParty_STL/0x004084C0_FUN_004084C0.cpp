#include <stddef.h>
#include <string.h>
struct _Cvtvec;
extern "C" int _Mbrtowc(wchar_t*, const char*, size_t, int*, const _Cvtvec*);
// Counts and converts a multibyte string to an allocated wide string.
// FUNCTION: 0x004084C0
wchar_t* __cdecl FUN_004084C0(const char* s, wchar_t* unused, const _Cvtvec& cvt) {
    wchar_t temp;
    unsigned count = 0;
    int state = 0;
    unsigned len = strlen(s) + 1;
    const char* p = s;
    unsigned remaining = len;
    while (remaining > 0) {
        int n = _Mbrtowc(&temp, p, remaining, &state, &cvt);
        if (n <= 0) break;
        remaining -= n;
        p += n;
        ++count;
    }
    ++count;
    wchar_t* result = new wchar_t[count];
    wchar_t* out = result;
    int state2 = 0;
    while (count > 0) {
        int n = _Mbrtowc(out, s, len, &state2, &cvt);
        if (n <= 0) break;
        --count;
        s += n;
        ++out;
    }
    *out = 0;
    return result;
}

