// Candidate for 0x00871880 D3DDriver::D3DPixelShader::SetParameterScalar. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
struct D3DPixelShader {
    void SetFloatConstant(int a, int b, int c);
    void SetParameterScalar(int a, int b);
};
}

// FUNCTION: 0x00871880
void D3DDriver::D3DPixelShader::SetParameterScalar(int a, int b)
{
    this->SetFloatConstant(a, b, 4);
}
