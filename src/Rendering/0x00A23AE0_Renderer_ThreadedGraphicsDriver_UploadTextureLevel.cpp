#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};

class TextureInternal {
public:
    void UnlockMutex();
    char pad0[0x28];
    int unk28;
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
    char pad0[0x600000];
    void* writeCursor;
    char pad1[8];
    int freeBytes;
    long pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void UploadTextureLevel(void* texture, int level, int* rect, int unused, void* data);
};
}

// FUNCTION: 0x00A23AE0
void Renderer::ThreadedGraphicsDriver::UploadTextureLevel(void* texture, int level, int* rect, int unused, void* data)
{
    Graphics::TextureInternal* tex = (Graphics::TextureInternal*)texture;
    ((Graphics::TextureInternal*)texture)->UnlockMutex();
    GraphicsCommandRing* ring = commandRing;
    int extra = tex->unk28;
    ring->freeBytes -= 0x24;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x24;
    }
    GraphicsCommandRing* r = commandRing;
    *(int*)r->writeCursor = 0x25;
    void** ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(void**)r->writeCursor = texture;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = level;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = rect[0];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = rect[2];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = rect[3];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = rect[1];
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(void**)r->writeCursor = data;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    r = commandRing;
    *(int*)r->writeCursor = extra;
    ppvVar1 = &r->writeCursor;
    *ppvVar1 = (char*)*ppvVar1 + 4;
    InterlockedIncrement(&commandRing->pendingCommands);
}
