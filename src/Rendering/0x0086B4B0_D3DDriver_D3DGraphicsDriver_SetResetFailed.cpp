// Candidate for 0x0086B4B0 D3DDriver::D3DGraphicsDriver::SetResetFailed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x16c / 4];
    bool resetFailed;
    void SetResetFailed(bool param_1);
};
}

// FUNCTION: 0x0086B4B0
void D3DDriver::D3DGraphicsDriver::SetResetFailed(bool param_1)
{
    resetFailed = param_1;
}
