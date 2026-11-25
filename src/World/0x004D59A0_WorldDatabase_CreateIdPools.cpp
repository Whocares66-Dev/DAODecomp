#include "WorldDatabase.h"

// FUNCTION: 0x004D59A0
void WorldDatabase::CreateIdPools()
{
    this->idPoolGroup0 = new IdPool(1, 0x3fffffff);
    this->idPoolGroup1 = new IdPool(0x40000000, 0x7fffffff);
    this->idPoolGroup2 = new IdPool(0x80000000, 0xfffffffe);
}
