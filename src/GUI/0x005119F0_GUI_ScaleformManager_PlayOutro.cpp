#include "GUI/ScaleformManager.h"
#include "gfx/GFxPlayer.h"
#include "GuiMovie.h"

// GuiMovie has no header yet: the member this calls and the flag it sets.


// FUNCTION: 0x005119F0
void GUI::ScaleformManager::PlayOutro(const ECBase::ECString& name) {
    GuiMovie* movie = FindMovie(name);
    if (movie != 0) {
        GFxValue result;
        GFxValue arg(L"Outro");
        movie->Invoke("_root.PlayScene", &result, &arg, 1);
        movie->outroStarted = true;
    }
}