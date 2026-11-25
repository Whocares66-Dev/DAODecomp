#include "Renderer/ThreadedGraphicsDriver.h"

namespace Renderer {

class GraphicsCommandRing;

}

// FUNCTION: 0x00A22060
int ::Renderer::ThreadedGraphicsDriver::vfunction7()
{
    return ((Graphics::GraphicsDriver *)wrappedDriver)->vfunction7();
}
