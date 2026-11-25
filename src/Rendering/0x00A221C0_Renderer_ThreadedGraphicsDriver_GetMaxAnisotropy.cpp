#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A221C0
int ::Renderer::ThreadedGraphicsDriver::GetMaxAnisotropy()
{
    if (wrappedDriver != 0) {
        return wrappedDriver->GetMaxAnisotropy();
    }
    return 1;
}
