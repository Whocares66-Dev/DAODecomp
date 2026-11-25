// Candidate for 0x00640070 GameModeController::IsLoading. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GameModeController.h"

// FUNCTION: 0x00640070
bool GameModeController::IsLoading()
{
    return currentMode == 9;
}
