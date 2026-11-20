struct localeinfo_struct;
extern int DAT_00C3EEE0;
extern localeinfo_struct DAT_00C15C50;
long __cdecl strtoxl(localeinfo_struct*, const char*, char**, int, int);

// Converts a string to a signed long using the CRT locale settings.
#pragma optimize("ys", on)
#pragma optimize("y", off)
// FUNCTION: 0x008E5CAC
long __cdecl FUN_008E5CAC(const char* str, char** end, int radix)
{
    if (DAT_00C3EEE0 == 0)
        return strtoxl(&DAT_00C15C50, str, end, radix, 0);
    return strtoxl(0, str, end, radix, 0);
}
#pragma optimize("y", on)

