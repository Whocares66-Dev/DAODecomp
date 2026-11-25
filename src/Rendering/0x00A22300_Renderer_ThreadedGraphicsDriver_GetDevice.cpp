#include "Renderer/ThreadedGraphicsDriver.h"

namespace Renderer {
class GraphicsCommandRing;

// stand-in for the wrapped driver: slots 0..61 are other virtuals, slot 62 = the wrapped GetDevice

}

// FUNCTION: 0x00A22300
void* ::Renderer::ThreadedGraphicsDriver::GetDevice()
{
    return ((WrappedDriver*)wrappedDriver)->Slot62();
}
