#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A08470
FxMemoryAllocationPolicy::FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate,
                                                   Allocate allocateDebug, Free free)
    : allocationType(kind), useMemoryPools(usePools), userAllocate(allocate), userAllocateDebug(allocateDebug),
      userFree(free)
{
}

// Empty: the exe folds it into 0x005BDCF0.
FxMemoryAllocationPolicy::~FxMemoryAllocationPolicy()
{
}

// FUNCTION: 0x00A084A0
void *__cdecl FUN_00A084A0(size_t size)
{
    return malloc(size);
}

// FUNCTION: 0x00A084B0
void *__cdecl FUN_00A084B0(size_t size)
{
    return ::operator new(size);
}

// FUNCTION: 0x00A084C0
void *__cdecl FUN_00A084C0(unsigned int size)
{
    void *p = ::operator new(size);
    _ReadWriteBarrier();
    return p;
}

// FUNCTION: 0x00A084D0
void FUN_00A084D0(void *p, size_t)
{
    ::operator delete(p);
}

} // namespace Face
} // namespace OC3Ent
