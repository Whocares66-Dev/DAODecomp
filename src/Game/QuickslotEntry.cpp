#include "QuickslotEntry.h"

// From src/Game/0x00629FD0_QuickslotEntry_QuickslotEntry.cpp
// FUNCTION: 0x00629FD0
QuickslotEntry::QuickslotEntry() : abilityId(0)
{
    resRef.FromCString("");
    errorReason = -1;
    flag68 = true;
}
