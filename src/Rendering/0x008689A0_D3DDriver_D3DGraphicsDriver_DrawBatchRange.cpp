#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver {
class D3DBatch {
public:
    void DrawRange(void* stateCache, int a2, int a3, int a4, int a5, int a6, int a7);
};

}

// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(Graphics::Batch* batch_, int p2, int p3, int p4, int p5, int p6, int p7)
{
    D3DBatch* batch = (D3DBatch*)batch_;
    batch->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7);
}
