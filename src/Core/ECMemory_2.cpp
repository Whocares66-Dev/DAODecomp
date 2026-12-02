#include "ECMemory/Pools.h"
#include "ECPrivate/MemoryManager.h"

extern ECPrivate::MemoryManager *g_memoryManager;
namespace ECMemory
{
extern bool s_poolFallbackEnabled;
}

namespace
{
class PoolIdGuard
{
  public:
    explicit PoolIdGuard(unsigned int id) : poolId(id)
    {
        ECMemory::PushPoolId(id);
    }
    ~PoolIdGuard()
    {
        ECMemory::PopPoolId(poolId);
    }

  private:
    unsigned int poolId;
};
} // namespace

// VC8 keeps the allocation result in the original register when the pool stack
// helpers are in a separate unit.
// FUNCTION: 0x00413700
void *__cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, const wchar_t *file, int line)
{
    PoolIdGuard scope(poolId);
    return ECMemory::Allocate(size, -1);
}

// FUNCTION: 0x004B92C0
void *__cdecl ECMemory::Allocate(unsigned int size, int alignShift)
{
    void *result = 0;
    if (g_memoryManager == 0)
    {
        if (!ECMemory::EnsureInitialized())
        {
            return 0;
        }
    }
    if (size == 0)
    {
        return 0;
    }
    unsigned int id = ECMemory::GetCurrentPoolId() & 0xffff;
    ECPrivate::Pool *pool = g_memoryManager->FindPoolById(id);
    if (pool != 0)
    {
        result = pool->Allocate(size, 0x7fffffff, 0x7fffffff, alignShift);
        if (result == 0 && ECMemory::s_poolFallbackEnabled)
        {
            int fallbackPolicy = pool->allocationFallbackPolicy;
            if (fallbackPolicy == 1 || fallbackPolicy == 0)
            {
                pool = g_memoryManager->FindPoolById(0);
                result = pool->Allocate(size, 0x7fffffff, 0x7fffffff, alignShift);
            }
        }
    }
    return result;
}
