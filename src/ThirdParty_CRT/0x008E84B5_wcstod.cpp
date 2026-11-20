extern "C" double __cdecl _wcstod_l(const wchar_t*, wchar_t**, void*);
#pragma optimize("s", on)
// FUNCTION: 0x008E84B5
extern "C" double __cdecl wcstod(const wchar_t* str, wchar_t** endptr) {
    return _wcstod_l(str, endptr, 0);
}
#pragma optimize("", on)
