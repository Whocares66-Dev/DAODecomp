// Candidate for 0x00871900 D3DDriver::D3DPixelShader::SetParameterVector. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DPixelShader {
public:
    void SetFloatConstant(unsigned int reg, const float* data, unsigned int count);
    void SetParameterVector(unsigned int reg, const float* data);
};
}

// FUNCTION: 0x00871900
void D3DDriver::D3DPixelShader::SetParameterVector(unsigned int reg, const float* data)
{
    SetFloatConstant(reg, data, 0x10);
}
