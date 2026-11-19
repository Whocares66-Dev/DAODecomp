#include <windows.h>

class GraphicsCommandRing {
public:
    char pad0[0x600000];
    unsigned int* writeCursor;   // +0x600000
    int pad1;                    // +0x600004
    int pad2;                    // +0x600008
    int freeBytes;               // +0x60000c
    LONG pendingCommands;        // +0x600010
};

class BufferStandIn {
public:
    virtual ~BufferStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual int slot4();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void UnlockBuffer(void* buffer);
};
}

// FUNCTION: 0x00A22EA0
void Renderer::ThreadedGraphicsDriver::UnlockBuffer(void* buffer)
{
    BufferStandIn* b = (BufferStandIn*)buffer;
    if ((b->unk14 & 2) != 0) {
        b->unk14 = 0;
        b->unk10 = 0;
        b->unk0C = 0;
        return;
    }
    int v = b->unk0C;
    if (v == 0) {
        v = b->slot4();
    }
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 0x14;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 0x14;
    }
    r = commandRing;
    *r->writeCursor = 0x26;
    r->writeCursor = r->writeCursor + 1;
    r = commandRing;
    *(void**)r->writeCursor = buffer;
    r->writeCursor = r->writeCursor + 1;
    r = commandRing;
    *(int*)r->writeCursor = b->unk10;
    r->writeCursor = r->writeCursor + 1;
    r = commandRing;
    *(int*)r->writeCursor = v;
    r->writeCursor = r->writeCursor + 1;
    r = commandRing;
    *(int*)r->writeCursor = b->unk14;
    r->writeCursor = r->writeCursor + 1;
    InterlockedIncrement(&commandRing->pendingCommands);
}
