// Candidate for 0x008192C0 Physics::PhysicsAllocator::realloc. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// 0x004136A0 ECMemory::ReallocateOrAllocate: cdecl, two stack arguments (ptr, size).
namespace ECMemory {
void* __cdecl ReallocateOrAllocate(void* ptr, unsigned int size);
}

namespace Physics {

class PhysicsAllocator {
public:
    void* realloc(void* memory, unsigned int size);
};

}

// FUNCTION: 0x008192C0
void* Physics::PhysicsAllocator::realloc(void* memory, unsigned int size)
{
    return ECMemory::ReallocateOrAllocate(memory, size);
}
