#include "GameModeController.h"
#include "CClientExoApp.h"

// FUNCTION: 0x00640100
bool GameModeController::HandleMessage_PauseMessage(const ::PauseMessage& message)
{
    g_clientExoApp->SetPaused(true, false);
    return true;
}
