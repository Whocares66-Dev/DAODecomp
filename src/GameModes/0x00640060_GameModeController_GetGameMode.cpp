#include "GameMode.h"


class GameModeController {
public:
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    int GetGameMode();
};

// FUNCTION: 0x00640060
int GameModeController::GetGameMode() {
    if (currentModeObject != 0) {
        return currentModeObject->modeNumber;
    }
    return -1;
}
