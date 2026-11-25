#include "Renderer/ThreadedGraphicsDriver.h"
#include "Graphics/Batch.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22BF0
void ::Renderer::ThreadedGraphicsDriver::DrawBatch(Graphics::Batch* batchp, int p2, int p3, int p4, int p5)
{
    Graphics::Batch* batch = batchp;
    unsigned flags = batch->vf04();
    GraphicsCommandRing* r = commandRing;
    if (flags & 0x10) {
        if (batch->indexed) {
            r->freeBytes = r->freeBytes + -0x2c;
            if (r->freeBytes <= 0) {
                g_graphics->WaitForRenderThread();
                r->freeBytes = r->freeBytes + -0x2c;
            }
            r = commandRing;
            *(int*)r->writeCursor = 0x23;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(void**)r->writeCursor = batch;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p4;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p5;
            r->writeCursor = (char*)r->writeCursor + 4;
            int uVar4 = batch->GetParam();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->GetResourceContext();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->GetVertexCount();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            int v = batch->vf1C();
            r = commandRing;
            *(int*)r->writeCursor = v;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->vf0C();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p2;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p3;
            r->writeCursor = (char*)r->writeCursor + 4;
            InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
            return;
        }
        r->freeBytes = r->freeBytes + -0x20;
        if (r->freeBytes <= 0) {
            g_graphics->WaitForRenderThread();
            r->freeBytes = r->freeBytes + -0x20;
        }
        r = commandRing;
        *(int*)r->writeCursor = 0x12;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(void**)r->writeCursor = batch;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p4;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p5;
        r->writeCursor = (char*)r->writeCursor + 4;
        int v = batch->GetParam();
        r = commandRing;
        *(int*)r->writeCursor = v;
        r->writeCursor = (char*)r->writeCursor + 4;
        int uVar4 = batch->vf0C();
        r = commandRing;
        *(int*)r->writeCursor = uVar4;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p2;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p3;
        r->writeCursor = (char*)r->writeCursor + 4;
        InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
        return;
    }
    r->freeBytes = r->freeBytes + -0x18;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes + -0x18;
    }
    r = commandRing;
    *(int*)r->writeCursor = 0x11;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(void**)r->writeCursor = batch;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p4;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p5;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p2;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = p3;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
}
