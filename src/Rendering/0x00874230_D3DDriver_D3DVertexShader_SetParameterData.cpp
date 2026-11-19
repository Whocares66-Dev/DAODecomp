namespace D3DDriver {

class ShaderParameter {
public:
    int pad0[7];
    int kind;                     // +0x1c
};

class D3DVertexShader {
public:
    int pad0[9];
    void SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b);
    void SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b);
    void SetBoolConstant(ShaderParameter* param, int a, int b);
    void SetParameterData(ShaderParameter* param, unsigned int a, unsigned int b);
};

}

// FUNCTION: 0x00874230
void D3DDriver::D3DVertexShader::SetParameterData(ShaderParameter* param, unsigned int a, unsigned int b)
{
    if (param != 0 && a != 0) {
        switch (param->kind) {
        case 1:
            SetFloatConstant(param, a, b);
            return;
        case 2:
            SetIntConstant(param, a, b);
            return;
        case 3:
            SetBoolConstant(param, a, b);
            return;
        }
    }
}
