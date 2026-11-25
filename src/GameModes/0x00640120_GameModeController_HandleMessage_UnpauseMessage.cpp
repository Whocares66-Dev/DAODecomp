#include "CClientExoApp.h"



class GameModeController {
public:
    bool HandleMessage_UnpauseMessage(void* msg);
};

// FUNCTION: 0x00640120
bool GameModeController::HandleMessage_UnpauseMessage(void* msg) {
    g_clientExoApp->SetPaused(0, 0);
    return true;
}
