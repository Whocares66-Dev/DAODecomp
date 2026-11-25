#include "D3DDriver/D3DGraphicsDriver.h"
// Candidate for 0x0086B4B0 D3DDriver::D3DGraphicsDriver::SetResetFailed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {

}

// FUNCTION: 0x0086B4B0
void D3DDriver::D3DGraphicsDriver::SetResetFailed(bool param_1)
{
    resetFailed = param_1;
}
