#include "ListItemLocation.h"
#include "SmartData/Attribute.h"
// Candidate for 0x007CAB80 ListItemLocation::GetSortMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.




// FUNCTION: 0x007CAB80
int ListItemLocation::GetSortMode()
{
    return sortMode.Get();
}
