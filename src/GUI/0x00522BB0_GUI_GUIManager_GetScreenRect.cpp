#include "GUI/GUIManager.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal* g_graphics;

// the viewport's size from the graphics object (inline: its pointer is held across both calls)
static __forceinline GUI::ScreenRect ViewportRect(Eclipse::IGraphicsInternal* graphics)
{
    int height = graphics->GetFrequency();
    int width = graphics->vf40();
    GUI::ScreenRect rect;
    rect.bottom = height;
    rect.right = width;
    return rect;
}

// FUNCTION: 0x00522BB0
GUI::ScreenRect GUI::GUIManager::GetScreenRect()
{
    return ViewportRect(g_graphics);
}
