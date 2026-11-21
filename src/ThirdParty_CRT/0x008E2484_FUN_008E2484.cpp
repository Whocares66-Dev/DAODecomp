// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <stdio.h>

// Reads elements through fread_s with an unspecified destination buffer size.
// FUNCTION: 0x008E2484
size_t __cdecl FUN_008E2484(void* dst, size_t elementSize, size_t count, FILE* file)
{
    return fread_s(dst, (size_t)-1, elementSize, count, file);
}
