class GuiMovie;

namespace GUI {
class ScaleformManager {
public:
    static void* __stdcall FindMovie(void* name);
    void HideMovie(void* name);
};
}

class GuiMovie {
public:
    void SendMouseMove(int* pos, int flag);
    void Step(float dt, float dt2, bool gated);
    void SetActive(bool active);
};

// FUNCTION: 0x00511990
void GUI::ScaleformManager::HideMovie(void* name) {
    GuiMovie* movie = (GuiMovie*)FindMovie(name);
    if (movie != 0) {
        int pos[2];
        pos[0] = 0;
        pos[1] = 0;
        movie->SendMouseMove(pos, 0);
        movie->Step(0.0f, 0.0f, false);
        movie->SetActive(false);
    }
}
