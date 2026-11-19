// Candidate for 0x00518CB0 GuiMovie::SetActive.

class GuiMovie {
public:
    char pad0[0x28];
    bool active;
    void RemoveFromRenderer();
    void SetActive(bool active);
};

// FUNCTION: 0x00518CB0
void GuiMovie::SetActive(bool active) {
    this->active = active;
    if (!active) {
        RemoveFromRenderer();
    }
}
