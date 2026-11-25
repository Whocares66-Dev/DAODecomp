#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A222D0 ::Renderer::ThreadedGraphicsDriver::~ThreadedGraphicsDriver.

namespace Renderer {
class GraphicsCommandRing;

}

// FUNCTION: 0x00A222D0
::Renderer::ThreadedGraphicsDriver::~ThreadedGraphicsDriver() throw()
{
    if (commandRing != 0) {
        ::operator delete(commandRing);
    }
    commandRing = 0;
}
