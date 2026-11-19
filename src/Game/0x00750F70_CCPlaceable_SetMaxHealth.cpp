// Candidate for 0x00750F70 CCPlaceable::SetMaxHealth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CCPlaceable.h>

// FUNCTION: 0x00750F70
void CCPlaceable::SetMaxHealth(int value)
{
    maxHealth = value;
}
