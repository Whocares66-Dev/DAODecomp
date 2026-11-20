#include <intrin.h>
void* __cdecl operator_new(unsigned int size);

// FUNCTION: 0x00A084C0
void* __cdecl operator_newDebug(unsigned int size)
{
    void* p = operator_new(size);
    _ReadWriteBarrier();
    return p;
}