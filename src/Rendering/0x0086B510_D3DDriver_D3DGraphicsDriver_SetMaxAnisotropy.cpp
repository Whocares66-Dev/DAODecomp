#include "D3DDriver/D3DGraphicsDriver.h"
// Candidate for 0x0086B510 D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {

} // namespace D3DDriver

// FUNCTION: 0x0086B510
void D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy(int value)
{
    maxAnisotropy = value;
}
