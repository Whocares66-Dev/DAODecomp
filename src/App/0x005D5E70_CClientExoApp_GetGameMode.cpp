class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;

    int GetGameMode();
};

// FUNCTION: 0x005D5E70
int CClientExoApp::GetGameMode()
{
    if (gameModeController != 0) {
        return gameModeController->GetGameMode();
    }
    return -1;
}
