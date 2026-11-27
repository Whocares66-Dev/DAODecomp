// Candidate for 0x0086B4E0 D3DDriver::D3DGraphicsDriver::SetTextureLoadSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "D3DDriver/D3DGraphicsDriver.h"


// FUNCTION: 0x00423EB0
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    renderStateValueTable[10] = width;
    renderStateValueTable[11] = height;
}
