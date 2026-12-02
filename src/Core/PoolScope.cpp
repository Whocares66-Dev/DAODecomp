#include "ECMemory/PoolScope.h"
#include "IntLimits.h"

namespace ECMemory
{
void PopPoolId(unsigned int id);
}

// From src/Core/0x004136F0_ECMemory_PoolScope_PoolScope.cpp
// FUNCTION: 0x004136F0
ECMemory::PoolScope::~PoolScope()
{
    ECMemory::PopPoolId(this->poolId);
}

// FUNCTION: 0x00413770
int __cdecl GetMaxInt()
{
    return 0x7FFFFFFF;
}
