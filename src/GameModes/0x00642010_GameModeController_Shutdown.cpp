// Candidate for 0x00642010 GameModeController::Shutdown.

#include "GameModeController.h"
#include "GameMode.h"



// FUNCTION: 0x00642010
void GameModeController::Shutdown()
{
    GameMode* m = currentModeObject;
    if (m != 0) {
        previousMode = m->modeNumber;
        m->Leave(-1);
    }
    ClearRequests();
    SetGameMode(-1, 0, 0);
    SwitchMode();
}
