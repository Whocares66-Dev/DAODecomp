#include "../../include/PlaceableStateTable/Row.h"

// From src/Game/0x00A3B9F0_PlaceableStateTable_Row_Row.cpp
// FUNCTION: 0x00A3B9F0
PlaceableStateTable::Row::Row()
{
    animations = 0;
    blockVis = 0;
    unsigned short* q = &result0;
    int n = 2;
    do {
        q[-1] = 0;
        q[0] = 0xffff;
        q[1] = 0xffff;
        q += 3;
    } while (--n != 0);
}
