// Candidate for 0x00874290 D3DDriver::D3DVertexShader::SetParameterVector. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DVertexShader {
public:
    void SetFloatConstant(unsigned int a, unsigned int b, int c);
    void SetParameterVector(unsigned int a, unsigned int b);
};
}

// FUNCTION: 0x00874290
void D3DDriver::D3DVertexShader::SetParameterVector(unsigned int a, unsigned int b)
{
    SetFloatConstant(a, b, 0x10);
}
