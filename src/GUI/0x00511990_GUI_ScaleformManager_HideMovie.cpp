#include "GUI/ScaleformManager.h"

// GuiMovie has no header yet: the members this calls.
class GuiMovie {
public:
    void SendMouseMove(int* pos, int flag);  // 0x00518860
    void Step(float dt, float dt2, bool gated);  // 0x0051ADA0
    void SetActive(bool active);  // 0x00518CB0
};

// FUNCTION: 0x00511990
void GUI::ScaleformManager::HideMovie(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        int pos[2];
        pos[0] = 0;
        pos[1] = 0;
        movie->SendMouseMove(pos, 0);
        movie->Step(0.0f, 0.0f, false);
        movie->SetActive(false);
    }
}