#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22080
unsigned int ::Renderer::ThreadedGraphicsDriver::PackColor(const float* color)
{
    return wrappedDriver->PackColor(color);
}
