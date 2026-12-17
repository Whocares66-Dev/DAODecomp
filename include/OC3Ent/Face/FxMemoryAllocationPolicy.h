#pragma once
// 0x00A08470 initializes the five policy fields. 0x00A08650 copies each field
// before installing the selected callbacks and optionally initializing the pools.
#include <stddef.h>

namespace OC3Ent
{
namespace Face
{
class FxMemoryAllocationPolicy
{
  public:
    typedef void *(__cdecl *Allocate)(size_t);
    // The debug callback also receives the allocating system's name.
    typedef void *(__cdecl *AllocateDebug)(size_t, const char *);
    typedef void(__cdecl *Free)(void *, size_t);

    FxMemoryAllocationPolicy()
        : allocationType(0), useMemoryPools(0), userAllocate(0), userAllocateDebug(0), userFree(0)
    {
    }
    FxMemoryAllocationPolicy(unsigned int kind, unsigned char usePools, Allocate allocate, AllocateDebug allocateDebug,
                             Free free); // 0x00A08470
    ~FxMemoryAllocationPolicy();         // folded Stub::NoOp (0x005BDCF0)

    FxMemoryAllocationPolicy &operator=(const FxMemoryAllocationPolicy &policy)
    {
        if (&policy != this)
        {
            allocationType = policy.allocationType;
            useMemoryPools = policy.useMemoryPools;
            userAllocate = policy.userAllocate;
            userAllocateDebug = policy.userAllocateDebug;
            userFree = policy.userFree;
        }
        return *this;
    }

    unsigned int allocationType;     // +0x00
    unsigned char useMemoryPools;    // +0x04
    Allocate userAllocate;           // +0x08
    AllocateDebug userAllocateDebug; // +0x0C
    Free userFree;                   // +0x10
};

void *AllocateDebugWithNew(unsigned int size, const char *system);
void FreeWithDelete(void *, unsigned int);
void FxClearMemoryPools();
void FxSetMemoryAllocationPolicy(const FxMemoryAllocationPolicy *);

} // namespace Face
} // namespace OC3Ent
