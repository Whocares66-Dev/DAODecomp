// Candidate for 0x00511940 GUI::ScaleformManager::StopMovie.

class GuiMovie;

namespace GUI {
class ScaleformManager {
public:
    static void* __stdcall FindMovie(void* name);
    static void __cdecl MouseToViewport(int* pos);
    static void __stdcall StopMovie(void* name);
};
}

class GuiMovie {
public:
    void SyncButtons(bool left, bool middle, bool right, int* pos);
    void FinishSceneFromGame();
};

// FUNCTION: 0x00511940
void __stdcall GUI::ScaleformManager::StopMovie(void* name) {
    GuiMovie* movie = (GuiMovie*)FindMovie(name);
    if (movie != 0) {
        int pos[2];
        MouseToViewport(pos);
        movie->SyncButtons(false, false, false, pos);
        movie->FinishSceneFromGame();
    }
}
