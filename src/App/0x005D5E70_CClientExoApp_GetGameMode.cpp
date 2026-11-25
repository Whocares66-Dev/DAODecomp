#include "GameModeController.h"

#include "CClientExoApp.h"


// FUNCTION: 0x005D5E70
int CClientExoApp::GetGameMode()
{
    if (gameModeController != 0) {
        return gameModeController->GetGameMode();
    }
    return -1;
}
