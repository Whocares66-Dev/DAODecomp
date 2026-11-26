#include <stdlib.h>

// Forwards allocation to malloc.
// FUNCTION: 0x00A084A0
void* __cdecl FUN_00A084A0(size_t size)
{
    return malloc(size);
}
