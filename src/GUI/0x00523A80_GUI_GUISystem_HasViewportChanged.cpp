#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
namespace GUI {

class GUIManager {
public:
    static GUIManager* Get();
    void* GetScreenRect(int* rect);
};

class GUISystem {
public:
    int pad0[0xf0 / 4];
    int rectLeft;
    int rectTop;
    int rectRight;
    int rectBottom;
    bool viewportFlag;
    bool HasViewportChanged();
};

}

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00523A80
bool GUI::GUISystem::HasViewportChanged()
{
    int a[4];
    int b[4];
    GUI::GUIManager::Get()->GetScreenRect(a);
    bool cur = g_graphics->IsFullScreen();
    bool changed;
    if (rectLeft == a[0] && rectTop == a[1] && rectRight == a[2] && rectBottom == a[3] && viewportFlag == cur) {
        changed = false;
    } else {
        changed = true;
    }
    viewportFlag = cur;
    int* r = (int*)GUI::GUIManager::Get()->GetScreenRect(b);
    rectLeft = r[0];
    rectTop = r[1];
    rectRight = r[2];
    rectBottom = r[3];
    return changed;
}
