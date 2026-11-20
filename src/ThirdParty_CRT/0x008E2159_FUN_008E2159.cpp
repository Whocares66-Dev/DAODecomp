struct localeinfo_struct;
extern int DAT_00C3EEE0;
extern localeinfo_struct DAT_00C15C50;
long long __cdecl strtoxq(localeinfo_struct*, char*, char**, int, int);
#pragma optimize("s", on)
#pragma optimize("y", off)
// Converts a string to a signed 64-bit integer using the current locale.
// FUNCTION: 0x008E2159
long long __cdecl FUN_008E2159(char* text, char** end, int radix)
{
    if (DAT_00C3EEE0 == 0)
        return strtoxq(&DAT_00C15C50, text, end, radix, 0);
    return strtoxq(0, text, end, radix, 0);
}
