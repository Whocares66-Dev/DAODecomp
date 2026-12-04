// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslAlloc.h"
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslUnknown_00442DD0.h"
#include <EASTL/allocator.h>
#include <EASTL/string.h>
#include <intrin.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: 0x0041CDD0
void *__cdecl FUN_0041CDD0(unsigned size, const char *, int)
{
    void *result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CDE0
void FUN_0041CDE0(void *p, int)
{
    free(p);
}

// FUNCTION: 0x0041CDF0
void *FESL::Alloc(unsigned size, ...)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    void *result = malloc(size);
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x0041CE30
void FESL::Free(void *p, unsigned int, ...)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

static __forceinline void *FeslAllocImpl(unsigned size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x0041CE80
void *__stdcall FUN_0041CE80(unsigned size, int unused)
{
    return FeslAllocImpl(size);
}

void *Fesl::ContainerAllocator::Allocate(unsigned bytes, int flags)
{
    return FeslAllocImpl(bytes);
}

// FUNCTION: 0x0041CEC0
void __stdcall FUN_0041CEC0(void *p, int size)
{
    Fesl::ContainerAllocator::deallocate(p, size);
}

// The named constructor (folded into 0x0041CE70) is defined in FeslUnknown_00421500.cpp, whose pool constructors
// inline it; the copy constructor is emitted by Fesl_block_0042C000_6.cpp, which inlines it.

Fesl::ContainerAllocator &Fesl::ContainerAllocator::operator=(const ContainerAllocator &)
{
    return *this;
}

void Fesl::ContainerAllocator::Free(void *memory, unsigned bytes)
{
    deallocate(memory, bytes);
}

void Fesl::InlinePtrVector::Allocator::Free(void *memory, unsigned size)
{
    Fesl::ContainerAllocator::deallocate(memory, size);
}

// EASTL's allocator under EASTL_USER_DEFINED_ALLOCATOR: the named constructor,
// the copy and the assignment are 0x0041CE70 (folded, nothing stored),
// allocate is 0x0041CE80 and deallocate 0x0041CEC0, all called out of line.
eastl::allocator::allocator(const char *)
{
}

eastl::allocator::allocator(const allocator &)
{
}

eastl::allocator &eastl::allocator::operator=(const allocator &)
{
    return *this;
}

// Folded with the other one-argument no-ops at 0x00455850.
void eastl::allocator::set_name(const char *)
{
}

void *eastl::allocator::allocate(size_t size, int flags)
{
    return FeslAllocImpl(size);
}

void eastl::allocator::deallocate(void *p, size_t size)
{
    Fesl::ContainerAllocator::deallocate(p, size);
}

// FESL's allocation callback only takes a size. Honor an alignment request
// when the callback's result meets it and release the block otherwise.
void *eastl::allocator::allocate(size_t size, size_t alignment, size_t offset, int flags)
{
    void *memory = FUN_0041CE80(size, flags);
    if (memory && alignment > 1 && (reinterpret_cast<size_t>(memory) + offset) % alignment != 0)
    {
        FUN_0041CEC0(memory, 0);
        return 0;
    }
    return memory;
}

// FUNCTION: 0x0041E210
void *FUN_0041E210(size_t size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x004214A0
void *__stdcall FUN_004214A0(unsigned n)
{
    unsigned count = n * 4;
    unsigned size = count + 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *p;
    if (DAT_00C1D9E0)
        p = DAT_00C1D9E0->vf07_Allocate(size, 0);
    else
        p = malloc(size);
    memset(p, 0, count);
    ((int *)p)[n] = -1;
    return p;
}

eastl::uint32_t_may_alias eastl::gEmptyString = 0;
