// Candidate for 0x00640100 GameModeController::HandleMessage_PauseMessage.

#include "CClientExoApp.h"


extern CClientExoApp* g_clientExoApp;  // 0x00C327EC

class GameModeController {
public:
    bool HandleMessage_PauseMessage(void* msg);
};

// FUNCTION: 0x00640100
bool GameModeController::HandleMessage_PauseMessage(void* msg) {
    g_clientExoApp->SetPaused(true, false);
    return true;
}
