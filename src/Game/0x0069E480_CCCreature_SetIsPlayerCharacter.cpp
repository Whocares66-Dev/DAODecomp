// Candidate for 0x0069E480 CCCreature::SetIsPlayerCharacter. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCCreature.h"


// FUNCTION: 0x0069E480
void CCCreature::SetIsPlayerCharacter(unsigned char isPlayerCharacter)
{
    charType = isPlayerCharacter;
}
