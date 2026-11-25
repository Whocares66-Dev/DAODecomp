#include "D3DDriver/D3DGraphicsDriver.h"
// Candidate for 0x00868D10 D3DDriver::D3DGraphicsDriver::SetVertexShader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

}

// FUNCTION: 0x00868D10
void D3DDriver::D3DGraphicsDriver::SetVertexShader(void* obj)
{
    stateCache.SetVertexShader(*(void**)((char*)obj + 0x18), false);
}
