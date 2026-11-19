// Candidate for 0x0070BE60 GameModeExplore::UpdatePlayerSteering. Check: python tools/daocheck.py <this file>

class PlayerSteering {
public:
    void Update(float dt);
};

class ControlledCreature {
public:
    int pad0[0x764 / 4];
    PlayerSteering* steering;
};

void* __cdecl GetControlledCreature();

class GameModeExplore {
public:
    void UpdatePlayerSteering(float dt);
};

// FUNCTION: 0x0070BE60
void GameModeExplore::UpdatePlayerSteering(float dt)
{
    ControlledCreature* creature = (ControlledCreature*)GetControlledCreature();
    if (creature) {
        creature->steering->Update(dt);
    }
}
