#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x008685D0
void D3DDriver::D3DGraphicsDriver::SetScissorRect(const tagRECT* rect)
{
    device->SetScissorRect(rect);
}
