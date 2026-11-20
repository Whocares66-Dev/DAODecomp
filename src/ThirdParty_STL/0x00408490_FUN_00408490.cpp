#include <stddef.h>
struct _Cvtvec;
struct mbstate_t { int value; };
void _Mbrtowc(wchar_t*, const char*, size_t, mbstate_t*, _Cvtvec*);
// Converts one byte to a wide character using an initially empty conversion state.
// FUNCTION: 0x00408490
wchar_t FUN_00408490(unsigned a, unsigned b, _Cvtvec* param) {
    wchar_t result = 0;
    mbstate_t state = {};
    _Mbrtowc(&result, reinterpret_cast<const char*>(&a), 1, &state, param);
    return result;
}
