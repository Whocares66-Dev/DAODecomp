#include "GameModeController.h"
#include "GameMode.h"



// FUNCTION: 0x00640060
int GameModeController::GetGameMode()
{
    if (currentModeObject != 0) {
        return currentModeObject->modeNumber;
    }
    return -1;
}
