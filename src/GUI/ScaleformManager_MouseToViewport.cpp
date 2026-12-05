// The original translation unit of the object 0x00510850..0x00510900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/ScaleformManager.h"
#include "GUI/ScaleformMemoryAllocator.h"
#include "GUI/ScaleformDebugMemoryAllocator.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GMemory.h"
#include "Input.h"
#include "Renderer/ScaleformRenderer.h"

extern Eclipse::IGraphicsInternal *g_graphics;

namespace GUI
{
extern ScaleformMemoryAllocator g_scaleformAllocator;
extern ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;
} // namespace GUI

// From src/GUI/0x00510850_GUI_ScaleformManager_MouseToViewport.cpp
// FUNCTION: 0x00510850
int *GUI::ScaleformManager::MouseToViewport(int *p)
{
    int local = 0x2b;
    Input::Get()->AxisPair(p, &local);
    Renderer::ScaleformRenderer *r = g_graphics->GetScaleformRenderer();
    if (r == 0 || !r->useFixedViewport)
    {
        return p;
    }
    if (p[0] >= r->fixedViewportLeft && p[1] <= r->width + r->fixedViewportLeft && p[1] >= r->fixedViewportTop &&
        p[1] <= r->height + r->fixedViewportTop)
    {
        p[0] = p[0] - r->fixedViewportLeft;
        p[1] = p[1] - r->fixedViewportTop;
        return p;
    }
    p[1] = -1;
    p[0] = -1;
    return p;
}

namespace GUI
{
// FUNCTION: 0x005108E0
void __cdecl InstallScaleformAllocators()
{
    GMemory::SetAllocator(&g_scaleformAllocator);
    GMemory::SetSystemAllocator(&g_scaleformAllocator);
    GMemory::SetDebugAllocator(&g_scaleformDebugAllocator);
}
} // namespace GUI
