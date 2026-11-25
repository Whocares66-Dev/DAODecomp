// Candidate for 0x007612A0 ItemLocation::CanAdd. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ItemLocation.h"

// FUNCTION: 0x007612A0
bool ItemLocation::CanAdd(CCItem* item, const ItemLocationKey& location)
{
    return item != 0;
}
