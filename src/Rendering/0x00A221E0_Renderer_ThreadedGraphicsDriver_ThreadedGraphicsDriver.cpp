// Candidate for 0x00A221E0 Renderer::ThreadedGraphicsDriver::ThreadedGraphicsDriver.

void* operator_new(unsigned int size);

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x180000];
    void* writeCursor;
    void* readCursor;
    void** dataEnd;
    unsigned int freeBytes;
    unsigned int pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    ThreadedGraphicsDriver(void* wrappedDriver);
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
};

}

// FUNCTION: 0x00A221E0
Renderer::ThreadedGraphicsDriver::ThreadedGraphicsDriver(void* wd)
{
    wrappedDriver = wd;
    GraphicsCommandRing* r = (GraphicsCommandRing*)operator_new(0x600018);
    if (r != 0) {
        r->writeCursor = r;
        r->readCursor = r;
        r->dataEnd = (void**)&r->writeCursor;
        r->freeBytes = 0x600000;
        r->pendingCommands = 0;
    } else {
        r = 0;
    }
    commandRing = r;
}
