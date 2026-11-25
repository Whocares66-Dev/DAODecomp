// Candidate for 0x007612B0 ItemLocation::CanRemove. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ItemLocation.h"

// FUNCTION: 0x007612B0
bool ItemLocation::CanRemove(CCItem* item)
{
    return item != 0;
}
