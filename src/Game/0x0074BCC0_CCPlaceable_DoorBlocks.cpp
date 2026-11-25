#include "CCPlaceable.h"
// Candidate for 0x0074BCC0 CCPlaceable::DoorBlocks.

#include "PlaceableStateTable.h"  // verified class header (tools/adopt.py)


// keeps its own CCPlaceable: C2065 'field_0x2C5' : undeclared identifier

// FUNCTION: 0x0074BCC0
bool CCPlaceable::DoorBlocks()
{
    if (active == 1 && stateTable != 0)
        return stateTable->GetBlockVis(state) != 0;
    return false;
}
