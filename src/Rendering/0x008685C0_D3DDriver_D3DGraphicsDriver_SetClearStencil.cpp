// Candidate for 0x008685C0 D3DDriver::D3DGraphicsDriver::SetClearStencil. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x108 / 4];
    unsigned int clearStencil;
    void SetClearStencil(unsigned int value);
};
}

// FUNCTION: 0x008685C0
void D3DDriver::D3DGraphicsDriver::SetClearStencil(unsigned int value)
{
    clearStencil = value;
}
