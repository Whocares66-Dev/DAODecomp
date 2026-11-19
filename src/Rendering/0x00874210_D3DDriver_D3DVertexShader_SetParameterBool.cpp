// Candidate for 0x00874210 D3DDriver::D3DVertexShader::SetParameterBool. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace D3DDriver {
class D3DVertexShader {
public:
    void SetBoolConstant(unsigned int reg, const int* values, unsigned int count);
    void SetParameterBool(unsigned int reg, int value);
};
}

// FUNCTION: 0x00874210
void D3DDriver::D3DVertexShader::SetParameterBool(unsigned int reg, int value)
{
    SetBoolConstant(reg, &value, 1);
}
