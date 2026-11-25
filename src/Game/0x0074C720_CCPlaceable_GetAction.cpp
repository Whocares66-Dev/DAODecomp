#include "CCPlaceable.h"
#include "PlaceableStateTable.h"  // verified class header (tools/adopt.py)


// keeps its own CCPlaceable: C2065 'field_0x2C4' : undeclared identifier

// FUNCTION: 0x0074C720
short CCPlaceable::GetAction(unsigned int param_1)
{
    unsigned short result = 0;
    if (stateTable != 0) {
        result = stateTable->GetAction(state, param_1);
        if (result == 4 && plot != 0)
            return 0;
    }
    return result;
}
