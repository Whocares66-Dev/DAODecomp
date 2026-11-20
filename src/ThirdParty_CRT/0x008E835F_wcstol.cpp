struct localeinfo_struct;
extern int DAT_00C3EEE0;
extern localeinfo_struct* DAT_00C15C50;
extern long __cdecl wcstoxl(localeinfo_struct**, const wchar_t*, wchar_t**, int, int);
#pragma optimize("s", on)
#pragma optimize("y", off)
// FUNCTION: 0x008E835F
long __cdecl wcstol(const wchar_t* str, wchar_t** endptr, int radix)
{
    if (DAT_00C3EEE0 == 0)
        return wcstoxl(&DAT_00C15C50, str, endptr, radix, 0);
    return wcstoxl(0, str, endptr, radix, 0);
}
