// Candidate for 0x008714F0 D3DDriver::D3DPixelShader::SetParameterBool. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DPixelShader {
public:
    void SetBoolConstant(unsigned reg, const bool* values, int count);
    void SetParameterBool(unsigned reg, bool value);
};
}

// FUNCTION: 0x008714F0
void D3DDriver::D3DPixelShader::SetParameterBool(unsigned reg, bool value)
{
    SetBoolConstant(reg, &value, 1);
}
