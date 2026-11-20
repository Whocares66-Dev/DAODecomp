#include <string.h>
void* __cdecl operator_new(unsigned int size);
// Copies a null-terminated string into newly allocated storage.
// FUNCTION: 0x004086B0
char* __cdecl FUN_004086B0(const char* source, char* dest, const void* cvt)
{
    unsigned int n = strlen(source) + 1;
    char* result = (char*)operator_new(n);
    char* p = result;
    while (n > 0) { *p = *source; --n; ++p; ++source; }
    return result;
}

