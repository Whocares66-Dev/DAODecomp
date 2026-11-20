extern int DAT_00C3EEE0;
extern char DAT_00C15C50;
unsigned long __cdecl strtoxl(void*, char*, char**, int, int);
#pragma optimize("y", off)
#pragma optimize("s", on)
// Converts a string to an unsigned long using the active locale.
// FUNCTION: 0x008E5CD5
unsigned long __cdecl _strtoul(char* text, char** end, int radix)
{
    if (DAT_00C3EEE0 == 0)
        return strtoxl(&DAT_00C15C50, text, end, radix, 1);
    return strtoxl(0, text, end, radix, 1);
}
