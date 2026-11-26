#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"

// GuiMovie has no header yet: the members this calls.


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