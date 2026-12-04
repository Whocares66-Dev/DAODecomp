#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include "ECPrivate/MemoryManager.h"
#include <string.h>
#include "ECMemory/PoolScope.h"
#include "ECPrivate/Block.h"
#include "Multithreading/ScopedLock.h"
#include "ECMemory/Pools.h"

namespace ECPrivate
{

} // namespace ECPrivate

namespace ECPrivate
{
} // namespace ECPrivate

// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    granule = size;
    return true;
}

// From src/Core/0x004BA9D0_ECPrivate_Pool_Reallocate.cpp

namespace ECMemory
{

__forceinline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}

__forceinline int BeginPool(PoolScope &scope, const int &id)
{
    scope.poolId = id;
    PushPoolId(scope.poolId);
    return scope.poolId;
}

} // namespace ECMemory

namespace
{

// Bytes ahead of the payload (size word, tags, free-list links) and the footer
// after it.
enum
{
    kBlockHeaderSize = 0x10,
    kBlockFooterSize = 8
};

} // namespace
