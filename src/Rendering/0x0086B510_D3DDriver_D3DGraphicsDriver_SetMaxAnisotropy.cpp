// Candidate for 0x0086B510 D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {

class D3DGraphicsDriver {
public:
    int pad0[0x10C / 4];
    int maxAnisotropy;
    void SetMaxAnisotropy(int value);
};

} // namespace D3DDriver

// FUNCTION: 0x0086B510
void D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy(int value)
{
    maxAnisotropy = value;
}
