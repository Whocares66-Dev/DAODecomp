#include "ECMemory/PoolScope.h"
#include "IntLimits.h"

namespace ECMemory
{
void PopPoolId(unsigned int id);
}

// From src/Core/0x004136F0_ECMemory_PoolScope_PoolScope.cpp
// FUNCTION: 0x004136F0
inline __declspec(noinline) ECMemory::PoolScope::~PoolScope()
{
    ECMemory::PopPoolId(this->poolId);
}

void dao_emit_PoolScope_dtor(ECMemory::PoolScope *p)
{
    p->~PoolScope();
}

// FUNCTION: 0x00413770
int __cdecl GetMaxInt()
{
    return 0x7FFFFFFF;
}
