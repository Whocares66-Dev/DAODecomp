#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A223A0 ::Renderer::ThreadedGraphicsDriver::DestroyViewport.

#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* addend);

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A223A0
void ::Renderer::ThreadedGraphicsDriver::DestroyViewport(Graphics::IViewport* viewport)
{
    typedef void (__thiscall *SlotFn)(void*, void*);
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[16];
        f(d, viewport);
        return;
    }
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 0x1a;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(void**)r->writeCursor = viewport;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((long volatile*)&commandRing->pendingCommands);
}
