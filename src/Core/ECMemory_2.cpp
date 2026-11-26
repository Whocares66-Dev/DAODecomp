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

struct ECMemoryThreadBlock {
    int pad0[2];
    unsigned int ids[32];
    unsigned int count;
};

namespace ECMemory {
    extern __declspec(thread) ECMemoryThreadBlock tlsBlock;
    void PushPoolId(unsigned int id);
}

struct ECMemoryPoolTls {
    char pad0[0x88];
    unsigned int poolIdCount;
};

namespace ECMemory {
__declspec(thread) static ECMemoryPoolTls g_poolTls;

// From src/Core/0x00413700_ECMemory_AllocateInPool.cpp
// FUNCTION: 0x00413700
void* __cdecl ECMemory::AllocateInPool(unsigned int size, int poolId, const wchar_t* file, int line)
{
    ECMemory::ScopedPool scope(poolId);
    return ECMemory::Allocate(size, -1);
}

// From src/Core/0x004B8B20_ECMemory_PushPoolId.cpp
// FUNCTION: 0x004B8B20
void __cdecl ECMemory::PushPoolId(unsigned int id)
{
    if (id != 0xffffffff) {
        unsigned int n = ECMemory::tlsBlock.count;
        if (n < 0x20) {
            ECMemory::tlsBlock.ids[n] = id;
            ECMemory::tlsBlock.count = n + 1;
        }
    }
}

// From src/Core/0x004B8B60_ECMemory_PopPoolId.cpp
// FUNCTION: 0x004B8B60
void __cdecl PopPoolId(unsigned int id)
{
    if (id != 0xffffffff) {
        if (g_poolTls.poolIdCount > 0) {
            g_poolTls.poolIdCount = g_poolTls.poolIdCount - 1;
        }
    }
}

}
