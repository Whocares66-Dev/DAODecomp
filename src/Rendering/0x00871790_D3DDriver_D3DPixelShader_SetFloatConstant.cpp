namespace D3DDriver {

class D3DStateCache {
public:
    int SetPixelShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused);
};

class ShaderParameter {
public:
    int pad0[7];
    int kind;                     // +0x1c
    unsigned int startRegister;   // +0x20
    unsigned int count;           // +0x24
    void* PackData(unsigned int a, unsigned int b, unsigned int* outCount);
};

class D3DPixelShader {
public:
    int pad0[9];
    D3DStateCache* stateCache;    // +0x24
    void SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b);
};

}

// FUNCTION: 0x00871790
void D3DDriver::D3DPixelShader::SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b)
{
    if (param && param->kind == 1) {
        unsigned int n = 0;
        void* data = param->PackData(a, b, &n);
        unsigned int count = param->count;
        if (n < count) {
            count = n;
        }
        stateCache->SetPixelShaderConstantF(param->startRegister, data, count, 0);
    }
}
