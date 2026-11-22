// Candidate for 0x0070B950 GameModeExplore::OnPausedChanged. Check: python tools/daocheck.py <this file>

#include "PlayerSteering.h"  // verified class header (tools/adopt.py)


void* GetControlledCreature();

class GameMode {
public:
    void OnPausedChanged(int paused);
};

// keeps its own GameModeExplore: C2352 'GameMode::OnPausedChanged' : illegal call of non-static member function
class GameModeExplore : public GameMode {
public:
    void OnPausedChanged(int paused);
};

// FUNCTION: 0x0070B950
void GameModeExplore::OnPausedChanged(int paused)
{
    GameMode::OnPausedChanged(paused);
    if ((unsigned char)paused == 0) {
        void* creature = GetControlledCreature();
        if (creature != 0) {
            PlayerSteering* steering = *(PlayerSteering**)((char*)creature + 0x764);
            steering->StopIfNoInput();
        }
    }
}
