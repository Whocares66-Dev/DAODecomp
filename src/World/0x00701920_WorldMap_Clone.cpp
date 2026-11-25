// Candidate for 0x00701920 WorldMap::Clone.

void* operator new(unsigned int size);

#include "WorldMap.h"


// FUNCTION: 0x00701920
SmartData::SmartObject* WorldMap::Clone()
{
    return new WorldMap(*this);
}
