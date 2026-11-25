#include "Renderer/ThreadedGraphicsDriver.h"

namespace Renderer {
class GraphicsCommandRing;

}

// FUNCTION: 0x00A21F30
Graphics::IViewport* ::Renderer::ThreadedGraphicsDriver::CreateViewport()
{
    return ((Graphics::GraphicsDriver*)wrappedDriver)->CreateViewport();
}
