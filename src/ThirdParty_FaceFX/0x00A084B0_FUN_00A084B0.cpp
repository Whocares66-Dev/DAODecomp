#include <new>

// Forwards allocation to global operator new.
// FUNCTION: 0x00A084B0
void* __cdecl FUN_00A084B0(size_t size)
{
    return ::operator new(size);
}
