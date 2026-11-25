#include "GUI/GUISystem.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00523A80
bool GUI::GUISystem::HasViewportChanged()
{
    GUI::ScreenRect current = GUIManager::Get()->GetScreenRect();
    bool fullScreen = g_graphics->IsFullScreen();
    bool changed;
    if (rect.left == current.left && rect.top == current.top && rect.right == current.right && rect.bottom == current.bottom && viewportFlag == fullScreen) {
        changed = false;
    } else {
        changed = true;
    }
    viewportFlag = fullScreen;
    rect = GUIManager::Get()->GetScreenRect();
    return changed;
}
