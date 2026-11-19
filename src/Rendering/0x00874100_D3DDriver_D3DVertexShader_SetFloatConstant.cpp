namespace D3DDriver {

class D3DStateCache {
public:
    int SetVertexShaderConstantF(unsigned int start_register, const void* data, unsigned int count, int unused);
};

class ShaderParameter {
public:
    int pad0[8];
    unsigned int startRegister;   // +0x20
    unsigned int count;           // +0x24
    void* PackData(unsigned int a, unsigned int b, unsigned int* outCount);
};

class D3DVertexShader {
public:
    int pad0[9];
    D3DStateCache* stateCache;    // +0x24
    void SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b);
};

}

// FUNCTION: 0x00874100
void D3DDriver::D3DVertexShader::SetFloatConstant(ShaderParameter* param, unsigned int a, unsigned int b)
{
    if (param) {
        unsigned int n = 0;
        void* data = param->PackData(a, b, &n);
        unsigned int count = param->count;
        if (n < count) {
            count = n;
        }
        stateCache->SetVertexShaderConstantF(param->startRegister, data, count, 0);
    }
}
