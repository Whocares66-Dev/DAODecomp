// Candidate for 0x008741F0 D3DDriver::D3DVertexShader::SetParameterScalar. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DVertexShader {
public:
    void SetFloatConstant(unsigned int reg, unsigned int value, unsigned int count);
    void SetParameterScalar(unsigned int reg, unsigned int value);
};
}

// FUNCTION: 0x008741F0
void D3DDriver::D3DVertexShader::SetParameterScalar(unsigned int reg, unsigned int value)
{
    SetFloatConstant(reg, value, 4);
}
