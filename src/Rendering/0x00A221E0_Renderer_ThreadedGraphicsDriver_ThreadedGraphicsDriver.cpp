#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A221E0
::Renderer::ThreadedGraphicsDriver::ThreadedGraphicsDriver(Graphics::GraphicsDriver* wd)
{
    wrappedDriver = wd;
    GraphicsCommandRing* r = (GraphicsCommandRing*)::operator new(0x600018);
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
