class GameModeController;

#include "CClientExoApp.h"



class GameModeController {
public:
    void SetGameMode(int mode, int a, int b);
};

#include "GameMode.h"

// FUNCTION: 0x007183A0
bool GameMode::HandleMessage_ShowPartyPickerMessage(void* message)
{
    g_clientExoApp->gameModeController->SetGameMode(0xc, 0, 0);
    return true;
}
