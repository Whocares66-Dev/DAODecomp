class GameMode {
public:
    int pad0[0x5c / 4];
    int unk5C;  // +0x5C
};

class GameModeController {
public:
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    int GetGameMode();
};

// FUNCTION: 0x00640060
int GameModeController::GetGameMode() {
    if (currentModeObject != 0) {
        return currentModeObject->unk5C;
    }
    return -1;
}
