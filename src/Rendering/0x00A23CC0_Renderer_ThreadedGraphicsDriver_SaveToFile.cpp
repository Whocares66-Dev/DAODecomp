#include <windows.h>
#include <string.h>

#pragma function(memcpy)

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

struct WStr {
    int pad0;
    const wchar_t* ptr;   // +0x04
    int pad8[4];          // +0x08..+0x17
    unsigned capacity;    // +0x18
};

class GraphicsCommandRing {
public:
    char pad0[0x600000];
    void* writeCursor;    // +0x600000
    int unk600004;
    int unk600008;
    int freeBytes;        // +0x60000c
    int pendingCommands;  // +0x600010
};

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {
class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void SaveToFile(int p1, WStr* path, int p3, int p4, int p5, int p6, int p7, int p8, int p9, bool p10);
};
}

// FUNCTION: 0x00A23CC0
void Renderer::ThreadedGraphicsDriver::SaveToFile(int p1, WStr* path, int p3, int p4, int p5, int p6, int p7, int p8, int p9, bool p10)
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

    const void* src = (path->capacity >= 8) ? (const void*)path->ptr : (const void*)&path->ptr;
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
