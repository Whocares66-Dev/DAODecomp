class GuiMovie {
public:
    int pad0[0x1c / 4];
    void* movieView;
    int pad1[(0x38 - 0x20) / 4];
    int state;
    char pad2[0x101 - 0x3c];
    bool outroStarted;
    void SendMouseMove(void* pos, int flags);
    void Invoke(const char* method, void* a, void* b, int c);
    void FinishSceneFromGame();
};

// FUNCTION: 0x00518CD0
void GuiMovie::FinishSceneFromGame() {
    int local[2];
    local[0] = 0;
    local[1] = 0;
    SendMouseMove(local, 0);
    if (movieView != 0) {
        Invoke("_root.FinishSceneFromGame", 0, 0, 0);
    }
    outroStarted = false;
    state = 1;
}
