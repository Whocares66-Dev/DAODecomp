#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x600000 / 4];
    void* writeCursor;
    int pad1[(0x60000c - 0x600004) / 4];
    int freeBytes;
    long pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void DrawBatch(void* batch, int p2, int p3, int p4, int p5);
};

}

class GraphicsBatch {
public:
    virtual void vf0();
    virtual unsigned vf1();
    virtual void vf2();
    virtual int vf3();
    virtual void vf4();
    virtual int vf5();
    virtual void vf6();
    virtual int vf7();
    virtual void vf8();
    virtual int vf9();
    virtual void vf10();
    virtual int vf11();
    int pad0[(0x18 - 4) / 4];
    bool indexed;
};

// FUNCTION: 0x00A22BF0
void Renderer::ThreadedGraphicsDriver::DrawBatch(void* batchp, int p2, int p3, int p4, int p5)
{
    GraphicsBatch* batch = (GraphicsBatch*)batchp;
    unsigned flags = batch->vf1();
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
            int uVar4 = batch->vf5();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->vf11();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->vf9();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            int v = batch->vf7();
            r = commandRing;
            *(int*)r->writeCursor = v;
            r->writeCursor = (char*)r->writeCursor + 4;
            uVar4 = batch->vf3();
            r = commandRing;
            *(int*)r->writeCursor = uVar4;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p2;
            r->writeCursor = (char*)r->writeCursor + 4;
            r = commandRing;
            *(int*)r->writeCursor = p3;
            r->writeCursor = (char*)r->writeCursor + 4;
            InterlockedIncrement(&commandRing->pendingCommands);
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
        int v = batch->vf5();
        r = commandRing;
        *(int*)r->writeCursor = v;
        r->writeCursor = (char*)r->writeCursor + 4;
        int uVar4 = batch->vf3();
        r = commandRing;
        *(int*)r->writeCursor = uVar4;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p2;
        r->writeCursor = (char*)r->writeCursor + 4;
        r = commandRing;
        *(int*)r->writeCursor = p3;
        r->writeCursor = (char*)r->writeCursor + 4;
        InterlockedIncrement(&commandRing->pendingCommands);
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
    InterlockedIncrement(&commandRing->pendingCommands);
}
