// Candidate for 0x005D5EA0 CClientExoApp::GetLoadingData.

class GameModeLoadInfo {
public:
    char pad0[0x130];
    void* unk130;
};

class GameMode {
public:
    char pad0[0x24];
    GameModeLoadInfo* unk24;
};

class GameModeController {
public:
    char pad0[0x58];
    GameMode* unk58;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;

    void* GetLoadingData();
};

// FUNCTION: 0x005D5EA0
void* CClientExoApp::GetLoadingData()
{
    GameMode* mode = gameModeController->unk58;
    GameModeLoadInfo* info = mode->unk24;
    if (info != 0) {
        return info->unk130;
    }
    return 0;
}
