// Candidate for 0x008192B0 Physics::PhysicsAllocator::mallocDEBUG. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <stddef.h>

// 0x00413660 operator_new: cdecl, one stack argument (the size).
void* operator_new(size_t size);

namespace Physics {

class PhysicsAllocator {
public:
    void* mallocDEBUG(size_t size, const char* file, int line);
};

}

// FUNCTION: 0x008192B0
void* Physics::PhysicsAllocator::mallocDEBUG(size_t size, const char* file, int line)
{
    return operator_new(size);
}
