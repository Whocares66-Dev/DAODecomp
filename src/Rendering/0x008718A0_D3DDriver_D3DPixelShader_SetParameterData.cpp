namespace D3DDriver {

class ShaderParameter {
public:
    int pad0[7];
    int type;              // +0x1c
};

class D3DPixelShader {
public:
    void SetParameterData(ShaderParameter* param, const void* data, unsigned int size);
    void SetBoolConstant(ShaderParameter* param, const void* data, unsigned int size);
    void SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b);
    void SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b);
};

}

// FUNCTION: 0x008718A0
void D3DDriver::D3DPixelShader::SetParameterData(ShaderParameter* param, const void* data, unsigned int size)
{
    if (param != 0 && data != 0) {
        switch (param->type) {
        case 1:
            SetFloatConstant(param, (unsigned int)data, size);
            return;
        case 2:
            SetIntConstant(param, (unsigned int)data, size);
            return;
        case 3:
            SetBoolConstant(param, data, size);
            return;
        }
    }
}
