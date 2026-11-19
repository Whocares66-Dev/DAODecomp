#include <windows.h>

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
#pragma function(memcpy)

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

struct PathData {
    int unk0;
    void* data;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned int capacity;
};

class GraphicsCommandRing {
public:
    int pad0[0x180000];
    void* writeCursor;
    int unk4;
    int unk8;
    int freeBytes;
    int pendingCommands;
};

namespace Renderer {
class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    __forceinline void PushDword(int v)
    {
        GraphicsCommandRing* r = commandRing;
        *(int*)r->writeCursor = v;
        r->writeCursor = (char*)r->writeCursor + 4;
    }
    void SaveToFileOther(int p1, PathData* path, int p3, int p4, int p5, int p6, int p7, int p8);
};
}

// FUNCTION: 0x00A23E20
void Renderer::ThreadedGraphicsDriver::SaveToFileOther(int p1, PathData* path, int p3, int p4, int p5, int p6, int p7, int p8)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 0x420;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x420;
    }
    PushDword(0x28);
    PushDword(p1);
    void* src;
    if (path->capacity >= 8)
        src = path->data;
    else
        src = (char*)path + 4;
    ring = commandRing;
    memcpy(ring->writeCursor, src, 0x400);
    ring->writeCursor = (char*)ring->writeCursor + 0x400;
    PushDword(p3);
    PushDword(p4);
    PushDword(p5);
    PushDword(p6);
    PushDword(p7);
    PushDword(p8);
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
