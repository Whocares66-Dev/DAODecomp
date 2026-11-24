#include <intrin.h>

// FUNCTION: 0x00A084C0
void* __cdecl operator_newDebug(unsigned int size)
{
    void* p = ::operator new(size);
    _ReadWriteBarrier();
    return p;
}