// Candidate for 0x0068CD50 GameModeDialog::UpdateCursorShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GameMode.h"

class GameModeDialog : public GameMode {
public:
    void UpdateCursorShape(float dt);
};

// FUNCTION: 0x0068CD50
void GameModeDialog::UpdateCursorShape(float dt)
{
    GameMode::UpdateIdleCursor(dt);
}
