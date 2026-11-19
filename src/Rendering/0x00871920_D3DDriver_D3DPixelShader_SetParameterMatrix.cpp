// Candidate for 0x00871920 D3DDriver::D3DPixelShader::SetParameterMatrix. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DPixelShader {
public:
    void SetParameterMatrix(int param1, int param2);
    void SetFloatConstant(int a, int b, int c);
};
}

// FUNCTION: 0x00871920
void D3DDriver::D3DPixelShader::SetParameterMatrix(int param1, int param2)
{
    SetFloatConstant(param1, param2, 0x40);
}
