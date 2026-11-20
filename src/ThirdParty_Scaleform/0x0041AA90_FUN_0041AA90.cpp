#include <windows.h>

// Allocates executable memory at the requested address and size.
// FUNCTION: 0x0041AA90
void* __stdcall FUN_0041AA90(void* address, SIZE_T size)
{
    return VirtualAlloc(address, size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
}
