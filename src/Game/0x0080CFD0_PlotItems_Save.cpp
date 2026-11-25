// Candidate for 0x0080CFD0 PlotItems::Save. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ItemLocation.h"
#include "PlotItems.h"


// FUNCTION: 0x0080CFD0
void PlotItems::Save(void* saveStruct)
{
    ItemLocation::SaveItemList(saveStruct, 0x3f53);
}
