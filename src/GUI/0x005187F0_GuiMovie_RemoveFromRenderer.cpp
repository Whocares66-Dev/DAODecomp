#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "gfx/GFxPlayer.h"
#include "Eclipse/IGraphicsInternal.h"
class GuiMovie {
public:
    int pad0[0x1c / 4];
    GPtr<GFxMovieView> movieView;
    char pad1[0x29 - 0x20];
    bool outroStarted;
    void RemoveFromRenderer();
};

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x005187F0
void GuiMovie::RemoveFromRenderer() {
    outroStarted = false;
    Eclipse::IGraphicsInternal* g = g_graphics;
    if (g) {
        g->RemoveGuiMovie(movieView);
    }
}
