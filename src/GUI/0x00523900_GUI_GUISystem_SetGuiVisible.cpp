// Candidate for 0x00523900 GUI::GUISystem::SetGuiVisible.

namespace GUI {

class ScaleformManager {
public:
    void SetRunning(bool on);
};

class GUISystem {
public:
    int pad0[0x7c / 4];
    bool guiVisible;
    char pad1[0x120 - 0x7c - 1];
    ScaleformManager* scaleformManager;
    void SetGuiVisible(bool visible);
};

}

// FUNCTION: 0x00523900
void GUI::GUISystem::SetGuiVisible(bool visible)
{
    guiVisible = visible;
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        m->SetRunning(visible);
        return;
    }
}
