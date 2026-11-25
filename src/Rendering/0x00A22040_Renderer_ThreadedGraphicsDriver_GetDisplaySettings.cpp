#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A22040 ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings.

namespace Renderer {
class GraphicsCommandRing;

}

// FUNCTION: 0x00A22040
void* ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings(void* out)
{
    typedef void (__thiscall *SlotFn)(void*, void*);
    void* d = wrappedDriver;
    SlotFn f = (SlotFn)(*(void***)d)[6];
    f(d, out);
    return out;
}
