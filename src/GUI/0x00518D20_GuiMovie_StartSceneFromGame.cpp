class GuiMovie {
public:
    char pad0[0x1c];
    void* movieView;
    void Invoke(const char* method, void* a, void* b, int c);
    void StartSceneFromGame();
};

// FUNCTION: 0x00518D20
void GuiMovie::StartSceneFromGame() {
    if (movieView != 0) {
        Invoke("_root.StartSceneFromGame", 0, 0, 0);
    }
}
