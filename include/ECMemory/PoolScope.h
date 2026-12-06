#pragma once

#include "ECMemory/Pools.h"

namespace ECMemory
{
// Makes a memory pool the current one for its lifetime (the pool-ID stack of Pools.h).
class PoolScope
{
  public:
    explicit PoolScope(const int &id) : poolId(id)
    {
        PushPoolId(poolId);
    }
    ~PoolScope();
    int poolId; // +0x0
};
} // namespace ECMemory
