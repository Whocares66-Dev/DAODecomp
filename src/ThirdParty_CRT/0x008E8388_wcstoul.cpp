// Candidate for 0x008E8778 FUN_008E8778. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct localeinfo_struct;

extern int DAT_00C3EEE0;
extern char DAT_00C15C50;

unsigned __int64 wcstoxl(localeinfo_struct* loc, wchar_t* str, wchar_t** endptr, int radix, int flags);

// Wide-string unsigned 64-bit parse (CRT _wcstoui64): calls wcstoxl with the default locale, or none if the thread locale is set.
#pragma optimize("s", on)
#pragma optimize("y", off)
// FUNCTION: 0x008E8388
unsigned __int64 FUN_008E8778(wchar_t* str, wchar_t** endptr, int radix)
{
    if (DAT_00C3EEE0 == 0) return wcstoxl((localeinfo_struct*)&DAT_00C15C50, str, endptr, radix, 1);
    return wcstoxl(0, str, endptr, radix, 1);
}
#pragma optimize("y", on)




