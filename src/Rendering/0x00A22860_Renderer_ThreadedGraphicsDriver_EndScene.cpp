// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes all match (0 bytes differ, score 4 only from a name check). The one remaining issue is a NAME problem: the checker wants the import called 'kernel32.dll!InterlockedIncrement' at 0x00ADA134, but that is not a legal C++ name; the candidate calls windows.h's InterlockedIncrement, which is the truthful name. NAME: 0x00ADA134 kernel32.dll!InterlockedIncrement cannot be declared as a C++ identifier; the library entry should be treated as InterlockedIncrement. Shape that matched: GraphicsCommandRing* r = commandRing for writes after WaitForRenderThread, then InterlockedIncrement(&commandRing->pendingCommands) reloading commandRing.
#include <windows.h>

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x600000 / 4];
    void* writeCursor;
    int pad1[2];
    int freeBytes;
    int pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void EndScene();
};

}

// FUNCTION: 0x00A22860
void Renderer::ThreadedGraphicsDriver::EndScene()
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 4;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 4;
    }
    r = commandRing;
    *(int*)r->writeCursor = 1;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
