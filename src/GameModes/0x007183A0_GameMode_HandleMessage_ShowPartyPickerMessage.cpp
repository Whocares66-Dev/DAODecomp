class GameModeController;

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class GameModeController {
public:
    void SetGameMode(int mode, int a, int b);
};

class GameMode {
public:
    bool HandleMessage_ShowPartyPickerMessage(void* message);
};

// FUNCTION: 0x007183A0
bool GameMode::HandleMessage_ShowPartyPickerMessage(void* message)
{
    g_clientExoApp->gameModeController->SetGameMode(0xc, 0, 0);
    return true;
}
