// The original translation unit of the object 0x0052BD90..0x0052BE40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Eclipse.h"

extern Eclipse::IGraphicsInternal *g_graphics;

namespace Eclipse
{
// FUNCTION: 0x0052BD90
void *__cdecl CreateGraphics()
{
    g_graphics = new IGraphicsInternal();
    return g_graphics;
}

// FUNCTION: 0x0052BE10
void __cdecl DestroyGraphics()
{
    if (g_graphics)
    {
        delete g_graphics;
        g_graphics = 0;
    }
}

} // namespace Eclipse
