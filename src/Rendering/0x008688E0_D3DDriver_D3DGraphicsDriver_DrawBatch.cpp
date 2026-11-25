#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DBatch.h"

// FUNCTION: 0x008688E0
void D3DDriver::D3DGraphicsDriver::DrawBatch(Graphics::Batch* batch_, int p2, int p3, int p4, int p5)
{
    D3DBatch* batch = (D3DBatch*)batch_;
    if (batch->vf04() & 0x10) {
        if (batch->indexed) {
            DrawBatchIndexedRange((int)batch, batch->GetParam(), batch->GetResourceContext(), batch->GetVertexCount(), batch->vf1C(), batch->vf0C(), p2, p3, p4, p5);
            return;
        }
        DrawBatchRange(batch, batch->GetParam(), batch->vf0C(), p2, p3, p4, p5);
        return;
    }
    batch->Draw(&stateCache, p2, p3, p4, p5);
}
