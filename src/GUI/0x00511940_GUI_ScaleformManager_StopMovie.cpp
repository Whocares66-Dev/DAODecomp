// Candidate for 0x00511940 GUI::ScaleformManager::StopMovie.

#include "GUI/ScaleformManager.h"

// GuiMovie has no header yet: the two members this calls.
class GuiMovie {
public:
    void SyncButtons(bool left, bool middle, bool right, int* pos);  // 0x00518BD0
    void FinishSceneFromGame();  // 0x00518CD0
};

// FUNCTION: 0x00511940
void GUI::ScaleformManager::StopMovie(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        int pos[2];
        MouseToViewport(pos);
        movie->SyncButtons(false, false, false, pos);
        movie->FinishSceneFromGame();
    }
}