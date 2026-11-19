// Candidate for 0x00871430 D3DDriver::D3DPixelShader::GetParameterRegister.

namespace D3DDriver {
class D3DPixelShader {
public:
    int GetParameterRegister(const D3DPixelShader* param);
    int pad0[8];
    void* device;
};
}

// FUNCTION: 0x00871430
int D3DDriver::D3DPixelShader::GetParameterRegister(const D3DPixelShader* param)
{
    if (param == 0) {
        return -1;
    }
    return (int)param->device;
}
