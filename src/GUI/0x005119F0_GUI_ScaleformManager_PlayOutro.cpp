#include "GUI/ScaleformManager.h"
#include "gfx/GFxPlayer.h"

// GuiMovie has no header yet: the member this calls and the flag it sets.
class GuiMovie {
public:
    bool Invoke(const char* method, GFxValue* result, const GFxValue* args, unsigned int count);  // 0x00518850
    char pad0[0x101];
    bool outroStarted;  // +0x101 (GuiMovie::Step polls _root.WaitingToBeStopped once it is set)
};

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