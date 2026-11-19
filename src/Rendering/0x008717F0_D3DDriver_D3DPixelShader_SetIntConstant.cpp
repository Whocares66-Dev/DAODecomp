namespace D3DDriver {
class D3DStateCache {
public:
    int SetPixelShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
};

class ShaderParameter {
public:
    int pad0[7];
    int kind;              // +0x1c
    unsigned int unk20;
    unsigned int unk24;
    void* PackData(unsigned int a, unsigned int b, unsigned int* out);
};

class D3DPixelShader {
public:
    void SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b);
    int pad0[9];
    D3DStateCache* unk24;  // +0x24
};
}

// FUNCTION: 0x008717F0
void D3DDriver::D3DPixelShader::SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b)
{
    if (param != 0 && param->kind == 2) {
        unsigned int count = 0;
        void* data = param->PackData(a, b, &count);
        unsigned int n = param->unk24;
        if (count < n) {
            n = count;
        }
        unk24->SetPixelShaderConstantI(param->unk20, data, n, 0);
    }
}
