#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x0052BD90
void* __cdecl CreateGraphics() {
    g_graphics = new Eclipse::IGraphicsInternal();
    return g_graphics;
}
