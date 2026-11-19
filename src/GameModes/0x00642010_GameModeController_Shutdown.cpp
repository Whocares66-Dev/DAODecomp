// Candidate for 0x00642010 GameModeController::Shutdown.

class GameMode {
public:
    virtual void unkV0();
    virtual void unkV1();
    virtual void unkV2();
    virtual void unkV3();
    virtual void unkV4();
    virtual void unkV5();
    virtual void unkV6();
    virtual void Leave(int arg);
    int pad0[0x58 / 4];
    int unk5C;  // +0x5C modeNumber
};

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
        previousMode = m->unk5C;
        m->Leave(-1);
    }
    ClearRequests();
    SetGameMode(-1, 0, 0);
    SwitchMode();
}
