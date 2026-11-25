#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x00869980
void D3DDriver::D3DGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    device->SetRenderTarget(index, 0);
}
