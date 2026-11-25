#include "Renderer/ThreadedGraphicsDriver.h"
// Candidate for 0x00A221A0 ::Renderer::ThreadedGraphicsDriver::SetMaxAnisotropy.

// FUNCTION: 0x00A221A0
void ::Renderer::ThreadedGraphicsDriver::SetMaxAnisotropy(int value)
{
    if (wrappedDriver) {
        typedef void (__thiscall *SlotFn)(void*, int);
        SlotFn f = (SlotFn)(*(void***)wrappedDriver)[94];
        f(wrappedDriver, value);
    }
}
