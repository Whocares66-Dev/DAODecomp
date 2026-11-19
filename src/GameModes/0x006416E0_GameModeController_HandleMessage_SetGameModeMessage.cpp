// Candidate for 0x006416E0 GameModeController::HandleMessage_SetGameModeMessage. Check: python tools/daocheck.py <this file>

struct GameModeMessage {
    int unk0;
    int mode;  // +0x4
};

class GameModeController {
public:
    void SetGameMode(int a, int b, int c);  // 0x006414A0
    bool HandleMessage_SetGameModeMessage(int* msg);
};

// FUNCTION: 0x006416E0
bool GameModeController::HandleMessage_SetGameModeMessage(int* msg) {
    SetGameMode(msg[1], 0, 0);
    return true;
}
