class GuiMovie {
public:
    char pad0[0x24];
    unsigned int flags;
    char pad1[0x38 - 0x28];
    int state;
    char pad2[0x101 - 0x3c];
    bool outroStarted;
    void Invoke(const char* method, void* a, void* b, int c);
    void StartSceneFromGame();
    void Rewind();
};

// FUNCTION: 0x00518E00
void GuiMovie::Rewind() {
    if (state != 2 || (flags & 4) != 0) {
        StartSceneFromGame();
    }
    if (outroStarted) {
        Invoke("_root.Rewind", 0, 0, 0);
    }
    state = 2;
    outroStarted = false;
}
