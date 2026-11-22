// Candidate for 0x0070BE60 GameModeExplore::UpdatePlayerSteering. Check: python tools/daocheck.py <this file>

#include "PlayerSteering.h"  // verified class header (tools/adopt.py)


class ControlledCreature {
public:
    int pad0[0x764 / 4];
    PlayerSteering* steering;
};

void* __cdecl GetControlledCreature();

#include <GameModeExplore.h>

// FUNCTION: 0x0070BE60
void GameModeExplore::UpdatePlayerSteering(float dt)
{
    ControlledCreature* creature = (ControlledCreature*)GetControlledCreature();
    if (creature) {
        creature->steering->Update(dt);
    }
}
