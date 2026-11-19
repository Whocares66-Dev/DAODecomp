// Candidate for 0x0070AB00 GameModeExplore::FlagSteeringReset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeExplore {
public:
    static bool s_steeringReset;
    void FlagSteeringReset();
};

bool GameModeExplore::s_steeringReset;

// FUNCTION: 0x0070AB00
void GameModeExplore::FlagSteeringReset()
{
    s_steeringReset = true;
}
