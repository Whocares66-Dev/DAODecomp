#include "Renderer/ThreadedGraphicsDriver.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include <string.h>

#pragma function(memcpy)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23CC0
void ::Renderer::ThreadedGraphicsDriver::SaveToFile(int p1, const ECBase::ECString& path, int p3, int p4, int p5, int p6, int p7, int p8, int p9, bool p10)
{
    int delta = -0x428;
    GraphicsCommandRing* r = commandRing;
    r->freeBytes += delta;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes += delta;
    }
    r = commandRing;
    *(int*)r->writeCursor = 0x27;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p1;
    r->writeCursor = (char*)r->writeCursor + 4;

    const void* src = path.c_str();
    r = commandRing;
    memcpy(r->writeCursor, src, 0x400);
    r->writeCursor = (char*)r->writeCursor + 0x400;

    r = commandRing;
    *(int*)r->writeCursor = p3;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p4;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p5;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p6;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p7;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p8;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p9;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned*)r->writeCursor = (p10 != false) ? 1u : 0u;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
