// Candidate for 0x008742B0 D3DDriver::D3DVertexShader::SetParameterMatrix. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DVertexShader {
public:
    void SetFloatConstant(int a, int b, int c);
    void SetParameterMatrix(int a, int b);
};
}

// FUNCTION: 0x008742B0
void D3DDriver::D3DVertexShader::SetParameterMatrix(int a, int b)
{
    SetFloatConstant(a, b, 0x40);
}
