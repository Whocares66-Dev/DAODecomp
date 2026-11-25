#include "GameMode.h"

class GameModeController {
public:
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    void OnPausedChanged(bool paused);
};

// FUNCTION: 0x006402F0
void GameModeController::OnPausedChanged(bool paused) {
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        mode->OnPausedChanged(paused);
    }
}
