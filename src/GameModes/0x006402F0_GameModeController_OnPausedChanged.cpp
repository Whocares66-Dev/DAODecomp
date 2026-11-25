#include "GameModeController.h"
#include "GameMode.h"


// FUNCTION: 0x006402F0
void GameModeController::OnPausedChanged(bool paused)
{
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        mode->OnPausedChanged(paused);
    }
}
