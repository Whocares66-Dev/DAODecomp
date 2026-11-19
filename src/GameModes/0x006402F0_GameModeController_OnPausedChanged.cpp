class GameMode {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void OnPausedChanged(bool paused);
};

class GameModeController {
public:
    int pad0[0x74 / 4];
    GameMode* currentModeObject;  // +0x74
    void OnPausedChanged(bool paused);
};

// FUNCTION: 0x006402F0
void GameModeController::OnPausedChanged(bool paused) {
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        mode->OnPausedChanged(paused);
    }
}
