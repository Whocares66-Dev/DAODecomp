#include "ECMemory/PoolScope.h"

namespace ECMemory {

void PushPoolId(int poolId) throw();
void PopPoolId(int poolId) throw();
void* Allocate(unsigned int size, int flags);

inline PoolScope::~PoolScope() { PopPoolId(poolId); }

class ScopedPool : public PoolScope {
public:
    ScopedPool(int id) { poolId = id; PushPoolId(id); }
};

void* __cdecl AllocateInPool(unsigned int size, int poolId, void* file, int line);

}

// FUNCTION: 0x00413700
void* __cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, void* file, int line)
{
    ECMemory::ScopedPool scope(poolId);
    return ECMemory::Allocate(size, -1);
}



