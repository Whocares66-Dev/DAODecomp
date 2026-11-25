#include "CCCreature.h"

// FUNCTION: 0x006A3750
int CCCreature::IsImmortal()
{
    bool isType = GetCurrentCommandType() == 0x26;
    if (immortal != 0 || isType)
        return 1;
    return 0;
}