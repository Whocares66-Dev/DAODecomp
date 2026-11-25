#include "WorldMap.h"

// FUNCTION: 0x006FFB20
bool WorldMap::IsTravelInProgress()
{
    return transitionBegun;
}
