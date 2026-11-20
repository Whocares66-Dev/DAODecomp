typedef unsigned short wint_t;
typedef void* _locale_t;
wint_t __cdecl _towlower_l(wint_t, _locale_t);
#pragma optimize("s", on)
// FUNCTION: 0x008F87FD
wint_t __cdecl _towlower(wint_t c)
{
    return _towlower_l(c, 0);
}
#pragma optimize("", on)
