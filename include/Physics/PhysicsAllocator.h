#pragma once
// Physics::PhysicsAllocator, the engine's NxUserAllocator (malloc/mallocDEBUG
// 0x008192B0/realloc 0x008192C0/free). Get() is inline: the scene constructor
// 0x0082DA80 expands it (the static's guard, its construction, atexit for its
// destructor); 0x008192E0 is its out-of-line copy.
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxUserAllocator.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
namespace Physics
{
class PhysicsAllocator : public NxUserAllocator
{
  public:
    static PhysicsAllocator *Get()
    {
        static PhysicsAllocator s_instance;
        return &s_instance;
    }
    virtual ~PhysicsAllocator()
    {
    }
    virtual void *malloc(NxU32 size);
    virtual void *malloc(NxU32 size, NxMemoryType type);
    virtual void *mallocDEBUG(NxU32 size, const char *fileName, int line);
    virtual void *mallocDEBUG(NxU32 size, const char *fileName, int line, const char *className, NxMemoryType type);
    virtual void *realloc(void *memory, NxU32 size);
    virtual void free(void *memory);
};
} // namespace Physics
