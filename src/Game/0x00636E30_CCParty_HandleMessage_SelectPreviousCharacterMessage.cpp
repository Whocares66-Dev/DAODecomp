// Candidate for 0x00636E30 CCParty::HandleMessage_SelectPreviousCharacterMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCParty.h"


// FUNCTION: 0x00636E30
bool CCParty::HandleMessage_SelectPreviousCharacterMessage(void* message)
{
    return CycleSelection(-1);
}
