// Candidate for 0x00876E80 D3DDriver::D3DRenderTarget::MarkUnbound. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DRenderTarget {
public:
    int pad0[5];
    unsigned int flags;
    void MarkUnbound();
};
}

// FUNCTION: 0x00876E80
void D3DDriver::D3DRenderTarget::MarkUnbound()
{
    flags = flags & 0xfffffeff;
}
