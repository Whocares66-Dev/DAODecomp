// Candidate for 0x00A222D0 Renderer::ThreadedGraphicsDriver::~ThreadedGraphicsDriver.

namespace ECMemory {
void operator_delete(void* p);
}

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {
class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
};
}

// FUNCTION: 0x00A222D0
Renderer::ThreadedGraphicsDriver::~ThreadedGraphicsDriver()
{
    if (commandRing != 0) {
        ECMemory::operator_delete(commandRing);
    }
    commandRing = 0;
}
