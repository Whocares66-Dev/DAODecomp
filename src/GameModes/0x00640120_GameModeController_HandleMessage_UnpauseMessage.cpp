#include "GameModeController.h"
#include "CClientExoApp.h"

// FUNCTION: 0x00640120
bool GameModeController::HandleMessage_UnpauseMessage(const ::UnpauseMessage& message)
{
    g_clientExoApp->SetPaused(0, 0);
    return true;
}
