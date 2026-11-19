#include <stddef.h>

int __cdecl atexit(void (__cdecl *func)(void));

class NxUserAllocator {
public:
    virtual void* Alloc(unsigned int size, int a2, int a3, int a4, int a5);
    virtual void mallocDEBUG() = 0;
    virtual void* __stdcall FMODMemoryAllocCallback(unsigned int size, int type);
    virtual void* Alloc(unsigned int size) = 0;
    virtual void* realloc(void* memory, unsigned int size) = 0;
    virtual void Free(void* block) = 0;
    virtual void vf18();
    virtual ~NxUserAllocator();
};

namespace Physics {

class PhysicsAllocator : public NxUserAllocator {
public:
    virtual void* Alloc(unsigned int size, int a2, int a3, int a4, int a5);
    virtual void mallocDEBUG();
    virtual void* __stdcall FMODMemoryAllocCallback(unsigned int size, int type);
    virtual void* Alloc(unsigned int size);
    virtual void* realloc(void* memory, unsigned int size);
    virtual void Free(void* block);
    static PhysicsAllocator* Get();
};

}

// FUNCTION: 0x008192E0
Physics::PhysicsAllocator* Physics::PhysicsAllocator::Get()
{
    static PhysicsAllocator s_instance;
    return &s_instance;
}
