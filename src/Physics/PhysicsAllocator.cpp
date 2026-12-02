#include <stddef.h>
#include "Physics/PhysicsAllocator.h"

#include <new>

// 0x004136A0 ECMemory::ReallocateOrAllocate: cdecl, two stack arguments (ptr,
// size).
namespace ECMemory
{
void *__cdecl ReallocateOrAllocate(void *ptr, unsigned int size);
}

// From src/Physics/0x008192B0_Physics_PhysicsAllocator_mallocDEBUG.cpp
// FUNCTION: 0x008192B0
void *Physics::PhysicsAllocator::mallocDEBUG(size_t size, const char *file, int line)
{
    return ::operator new(size);
}

// From src/Physics/0x008192C0_Physics_PhysicsAllocator_realloc.cpp
// FUNCTION: 0x008192C0
void *Physics::PhysicsAllocator::realloc(void *memory, unsigned int size)
{
    return ECMemory::ReallocateOrAllocate(memory, size);
}

// The base's inline virtuals, emitted with its vftable (PhysicsAllocator's
// constructor stores it first).
// FUNCTION: 0x00818770 NxUserAllocator::mallocDEBUG
// FUNCTION: 0x00818790 NxUserAllocator::malloc

// Taking the address emits the out-of-line copy of the inline singleton getter.
// FUNCTION: 0x008192E0 Physics::PhysicsAllocator::Get
Physics::PhysicsAllocator *(*GetPhysicsAllocator)() = &Physics::PhysicsAllocator::Get;
