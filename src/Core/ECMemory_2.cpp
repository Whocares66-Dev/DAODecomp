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
