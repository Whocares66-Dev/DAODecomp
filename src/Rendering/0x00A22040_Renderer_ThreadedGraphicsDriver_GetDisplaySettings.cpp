#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A22040 ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings.

namespace Renderer {
class GraphicsCommandRing;

}

// FUNCTION: 0x00A22040
void* ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings(void* out)
{
    wrappedDriver->GetDisplaySettings(out);
    return out;
}
