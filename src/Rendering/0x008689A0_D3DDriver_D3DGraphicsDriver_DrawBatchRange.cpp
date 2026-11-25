#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DGraphicsDriver.h"

// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(Graphics::Batch* batch, int p2, int p3, int p4, int p5, int p6, int p7)
{
    ((D3DBatch*)batch)->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7);
}
