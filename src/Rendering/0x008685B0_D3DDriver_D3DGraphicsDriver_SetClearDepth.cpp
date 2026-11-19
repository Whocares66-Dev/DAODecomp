// Candidate for 0x008685B0 D3DDriver::D3DGraphicsDriver::SetClearDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x110 / 4];
    float clearDepth;
    void SetClearDepth(float depth);
};
}

// FUNCTION: 0x008685B0
void D3DDriver::D3DGraphicsDriver::SetClearDepth(float depth)
{
    clearDepth = depth;
}
