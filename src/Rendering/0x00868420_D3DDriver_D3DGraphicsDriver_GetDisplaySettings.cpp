#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00868420
DisplaySettings D3DDriver::D3DGraphicsDriver::GetDisplaySettings()
{
    DisplaySettings r;
    if (parameterCopy != 0) {
        r.width = parameterCopy->width;
        r.height = parameterCopy->height;
    } else {
        D3DDISPLAYMODE mode;
        device->GetDisplayMode(0, &mode);
        r.width = mode.Width;
        r.height = mode.Height;
    }
    r.windowed = windowed;
    return r;
}
