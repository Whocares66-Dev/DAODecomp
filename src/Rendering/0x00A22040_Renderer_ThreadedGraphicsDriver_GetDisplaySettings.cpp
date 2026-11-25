#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22040
DisplaySettings Renderer::ThreadedGraphicsDriver::GetDisplaySettings()
{
    return wrappedDriver->GetDisplaySettings();
}
