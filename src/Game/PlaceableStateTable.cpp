#include "../../include/PlaceableStateTable.h"

#include <stddef.h>
namespace {
typedef PlaceableStateTable StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x0 ? 1 : -1];
typedef char StdOffset0_useCount[offsetof(StdLayoutClass0, useCount) == 0x1C ? 1 : -1];
typedef char StdOffset0_stateCount[offsetof(StdLayoutClass0, stateCount) == 0x20 ? 1 : -1];
typedef char StdOffset0_rows[offsetof(StdLayoutClass0, rows) == 0x24 ? 1 : -1];
}

// From src/Game/0x00A3BA20_PlaceableStateTable_PlaceableStateTable.cpp
// FUNCTION: 0x00A3BA20
PlaceableStateTable::~PlaceableStateTable() throw()
{
    int i = 0;
    if (stateCount > 0) {
        do {
            if (rows[i].animations != 0) {
                delete rows[i].animations;
                rows[i].animations = 0;
            }
            ++i;
        } while (i < stateCount);
    }
    if (rows != 0) {
        delete rows;
        rows = 0;
    }
}

// From src/Game/0x00A3BA80_PlaceableStateTable_GetTransitionAnimation.cpp
// FUNCTION: 0x00A3BA80
unsigned int PlaceableStateTable::GetTransitionAnimation(unsigned short fromState, unsigned short toState)
{
    if (toState == 0xffff) {
        toState = fromState;
    }
    if ((int)(unsigned int)fromState < stateCount && (int)(unsigned int)toState < stateCount) {
        return rows[fromState].animations[toState];
    }
    return 0;
}

// From src/Game/0x00A3BAC0_PlaceableStateTable_GetBlockVis.cpp
// FUNCTION: 0x00A3BAC0
unsigned int PlaceableStateTable::GetBlockVis(int state)
{
    if (state < stateCount && state >= 0) {
        return rows[state].blockVis;
    }
    return 0;
}

// From src/Game/0x00A3BAE0_PlaceableStateTable_GetAction.cpp
// FUNCTION: 0x00A3BAE0
unsigned short PlaceableStateTable::GetAction(int state, int index)
{
    unsigned short result = 0;
    if (state >= 0 && state < stateCount && index >= 0 && index < 2) {
        result = (&rows[state].action0)[index * 3];
    }
    return result;
}

// From src/Game/0x00A3BB10_PlaceableStateTable_GetActionResult.cpp
// FUNCTION: 0x00A3BB10
unsigned short PlaceableStateTable::GetActionResult(int state, unsigned int action, unsigned int variation)
{
    unsigned short result = 0xffff;
    if (state >= 0 && state < stateCount && action != 0) {
        Row* row = &rows[state];
        int i = 0;
        unsigned short* p = &row->action0;
        for (; i < 2; ++i) {
            if (*p == action) {
                if ((unsigned char)variation == 0) {
                    result = (&row->result0)[i * 3];
                } else {
                    result = (&row->result0Variation)[i * 3];
                }
                break;
            }
            p += 3;
        }
    }
    return result;
}
