class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

class DADM {
public:
    bool IsGameModePregame();
};

// FUNCTION: 0x004A52F0
bool DADM::IsGameModePregame()
{
    bool result = false;
    if (g_clientExoApp != 0) {
        GameModeController* gm = g_clientExoApp->gameModeController;
        if (gm != 0) {
            result = (gm->currentMode == 8);
        }
    }
    return result;
}
