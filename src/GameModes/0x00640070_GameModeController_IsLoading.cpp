// Candidate for 0x00640070 GameModeController::IsLoading. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeController {
public:
    int pad0[0x78 / 4];
    int currentMode;  // +0x78
    bool IsLoading();
};

// FUNCTION: 0x00640070
bool GameModeController::IsLoading() {
    return currentMode == 9;
}
