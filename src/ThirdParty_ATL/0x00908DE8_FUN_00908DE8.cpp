#include <windows.h>
#pragma optimize("sy", on)
#pragma optimize("y", off)
// Retrieves the current thread's ANSI code page, falling back to the system
// code page.
// FUNCTION: 0x00908DE8
unsigned int FUN_00908DE8()
{
    unsigned int codePage = 0;
    char buffer[7];
    LCID locale = GetThreadLocale();
    if (GetLocaleInfoA(locale, LOCALE_IDEFAULTANSICODEPAGE, buffer, 7))
    {
        const char *p = buffer;
        while (*p)
        {
            codePage = codePage * 10 + *p++ - '0';
        }
    }
    if (!codePage)
        codePage = GetACP();
    return codePage;
}
