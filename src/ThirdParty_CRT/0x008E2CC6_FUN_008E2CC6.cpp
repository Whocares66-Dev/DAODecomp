#include <stdio.h>

FILE* __cdecl _fsopen(const char* filename, const char* mode, int share);

#pragma optimize("s", on)
// Opens a file with the default sharing mode by forwarding to _fsopen.
// FUNCTION: 0x008E2CC6
FILE* __cdecl FUN_008E2CC6(const char* filename, const char* mode)
{
    return _fsopen(filename, mode, 0x40);
}
#pragma optimize("", on)
