// Candidate for 0x005D5E90 CClientExoApp::SetGameMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeController {
public:
    void SetGameMode(int mode, int force, void* data);
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;

    void SetGameMode(int mode, int force, void* data);
};

// FUNCTION: 0x005D5E90
void CClientExoApp::SetGameMode(int mode, int force, void* data)
{
    gameModeController->SetGameMode(mode, force, data);
}
