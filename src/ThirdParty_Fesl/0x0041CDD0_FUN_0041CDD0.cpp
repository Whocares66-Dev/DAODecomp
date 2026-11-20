#include <stddef.h>
#include <intrin.h>

extern "C" void* __cdecl malloc(size_t size);

// FUNCTION: 0x0041CDD0
void __cdecl FUN_0041CDD0(size_t size)
{
    malloc(size);
    _ReadWriteBarrier();
}
