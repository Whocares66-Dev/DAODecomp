#pragma once

#include "ECMemory/Pools.h"

// The pool-ID stack's C entry points (IPlatform): callers keep no unwind state
// around them (every expanded ~PoolScope calls PoolIdPop 0x00413690 with none).
extern "C"
{
    unsigned int __cdecl PoolIdTop(); // 0x00413670
    void __cdecl PoolIdPush(unsigned int id);
    void __cdecl PoolIdPop(unsigned int id);
}

namespace ECMemory
{
// Makes a memory pool the current one for its lifetime (the pool-ID stack of Pools.h).
class PoolScope
{
  public:
    explicit PoolScope(const int &id);
    ~PoolScope();
    int poolId; // +0x0
};

#ifndef ECMEMORY_POOLSCOPE_EXTERNAL_CTOR
inline PoolScope::PoolScope(const int &id) : poolId(id)
{
    ::PoolIdPush(poolId);
}
#endif

// Inline: every user expands it (a call of PoolIdPop 0x00413690); the one out-of-line copy (0x004136F0, IPlatform)
// is called only from unwind funclets.
inline PoolScope::~PoolScope()
{
    ::PoolIdPop(poolId);
}
} // namespace ECMemory
