#include "ECMemory/PoolScope.h"
#include "ECMemory/StringAllocator.h"

namespace ECMemory {

void PushPoolId(int poolId) throw();
void PopPoolId(int poolId) throw();
void* Allocate(unsigned int size, int flags);

inline PoolScope::~PoolScope() { PopPoolId(poolId); }

class ScopedPool : public PoolScope {
public:
    ScopedPool(int id) { poolId = id; PushPoolId(id); }
};

}

// FUNCTION: 0x00413700
void* __cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, const wchar_t* file, int line)
{
    ECMemory::ScopedPool scope(poolId);
    return ECMemory::Allocate(size, -1);
}



