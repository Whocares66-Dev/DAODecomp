#include "../../include/ECMemory/PoolScope.h"

namespace ECMemory {
void PopPoolId(unsigned int id);
}

// From src/Core/0x004136F0_ECMemory_PoolScope_PoolScope.cpp
// FUNCTION: 0x004136F0
ECMemory::PoolScope::~PoolScope()
{
    ECMemory::PopPoolId(this->poolId);
}
