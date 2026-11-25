// Candidate for 0x00642010 GameModeController::Shutdown.

#include "GameMode.h"


class GameModeController {
public:
    void Shutdown();
    void ClearRequests();
    void SetGameMode(int mode, int a, int* b);
    void SwitchMode();
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    int pad1[(0x88 - 0x78) / 4];
    int previousMode;  // +0x88
};

// FUNCTION: 0x00642010
void GameModeController::Shutdown() {
    GameMode* m = currentModeObject;
    if (m != 0) {
        previousMode = m->modeNumber;
        m->Leave(-1);
    }
    ClearRequests();
    SetGameMode(-1, 0, 0);
    SwitchMode();
}
