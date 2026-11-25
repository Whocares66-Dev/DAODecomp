#include "Renderer/ThreadedGraphicsDriver.h"
#include "ECBase/ECString.h"
#include <windows.h>

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
#pragma function(memcpy)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23E20
void ::Renderer::ThreadedGraphicsDriver::SaveToFileOther(int p1, const ECBase::ECString& path, int p3, int p4, int p5, int p6, int p7, int p8)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 0x420;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x420;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x28;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p1;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    const void* src = path.c_str();
    ring = commandRing;
    memcpy(ring->writeCursor, src, 0x400);
    ring->writeCursor = (char*)ring->writeCursor + 0x400;
    ring = commandRing;
    *(int*)ring->writeCursor = p3;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p4;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p5;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p6;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p7;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = p8;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
