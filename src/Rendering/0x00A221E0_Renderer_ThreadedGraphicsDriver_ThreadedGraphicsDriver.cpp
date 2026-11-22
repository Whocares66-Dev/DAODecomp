// Candidate for 0x00A221E0 Renderer::ThreadedGraphicsDriver::ThreadedGraphicsDriver.

#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {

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
        r->unk600008 = (int)&r->writeCursor;
        r->freeBytes = 0x600000;
        r->pendingCommands = 0;
    } else {
        r = 0;
    }
    commandRing = r;
}
