// Candidate for 0x00876E80 D3DDriver::D3DRenderTarget::MarkUnbound. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "D3DDriver/D3DRenderTarget.h"

// FUNCTION: 0x00876E80
void D3DDriver::D3DRenderTarget::MarkUnbound()
{
    flags = flags & 0xfffffeff;
}
