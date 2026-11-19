// Candidate for 0x005184E0 GuiMovie::SetTimeScale.

class GuiMovie {
public:
    int pad0[0x30 / 4];
    float timeScale;
    void SetTimeScale(float scale);
};

// FUNCTION: 0x005184E0
void GuiMovie::SetTimeScale(float scale) {
    timeScale = scale;
    if (scale > 5.0f) {
        timeScale = 5.0f;
    }
}
