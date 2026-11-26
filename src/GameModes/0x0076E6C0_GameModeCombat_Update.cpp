// Candidate for 0x0076E6C0 GameModeCombat::Update. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <GameModeExplore.h>

class GameModeCombat : public GameModeExplore {
public:
    void Update(float dt);
};

// FUNCTION: 0x0076E6C0
void GameModeCombat::Update(float dt)
{
    GameModeExplore::Update(dt);
}
