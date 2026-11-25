#include "Renderer/ThreadedGraphicsDriver.h"

namespace Renderer {
class GraphicsCommandRing;

// stand-in for the wrapped driver: slots 0..88 are other virtuals, slot 89 = GetUmbraRenderer

}

// FUNCTION: 0x00A222B0
void* ::Renderer::ThreadedGraphicsDriver::GetUmbraRenderer()
{
    return ((WrappedDriver*)wrappedDriver)->GetUmbraRenderer();
}
