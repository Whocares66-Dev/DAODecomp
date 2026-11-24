// Candidate for 0x007532D0 CCItem::GetRuneSlotMask. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



// FUNCTION: 0x007532D0
#include "CCItem.h"
unsigned int CCItem::GetRuneSlotMask()
{
    return runeSlotMask.Get();
}
