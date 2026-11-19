// Candidate for 0x0070AB00 GameModeExplore::FlagSteeringReset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#define DAOH_STATIC_s_steeringReset bool
#include <GameModeExplore.h>

bool GameModeExplore::s_steeringReset;

// FUNCTION: 0x0070AB00
void GameModeExplore::FlagSteeringReset()
{
    s_steeringReset = true;
}
