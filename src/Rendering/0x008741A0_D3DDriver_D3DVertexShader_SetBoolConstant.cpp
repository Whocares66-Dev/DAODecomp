namespace D3DDriver {

class ShaderParameter {
public:
    int pad0[8];
    unsigned int startRegister;   // +0x20
    unsigned int count;           // +0x24
    void* PackData(int a, int b, unsigned int* outCount);
};

class D3DStateCache {
public:
    int SetVertexShaderConstantB(unsigned int start_register, const void* data, unsigned int count, int unused);
};

class D3DVertexShader {
public:
    int pad0[9];
    D3DStateCache* stateCache;    // +0x24
    void SetBoolConstant(ShaderParameter* param, int a, int b);
    void SetParameterScalar(unsigned int reg, unsigned int value);
};

}

// FUNCTION: 0x008741A0
void D3DDriver::D3DVertexShader::SetBoolConstant(ShaderParameter* param, int a, int b)
{
    if (param != 0) {
        unsigned int n = 0;
        void* data = param->PackData(a, b, &n);
        unsigned int count = param->count;
        if (n < count) {
            count = n;
        }
        stateCache->SetVertexShaderConstantB(param->startRegister, data, count, 0);
    }
}
