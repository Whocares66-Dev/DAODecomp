namespace D3DDriver {
class D3DStateCache {
public:
    int SetVertexShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
};

class ShaderParameter {
public:
    int pad0[8];
    unsigned int unk20;
    unsigned int unk24;
    void* PackData(unsigned int a, unsigned int b, unsigned int* out);
};

class D3DVertexShader {
public:
    int pad0[9];
    D3DStateCache* unk24;
    void SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b);
};
}

// FUNCTION: 0x00874150
void D3DDriver::D3DVertexShader::SetIntConstant(ShaderParameter* param, unsigned int a, unsigned int b)
{
    if (param != 0) {
        unsigned int count = 0;
        void* data = param->PackData(a, b, &count);
        unsigned int n = param->unk24;
        if (count < n) {
            n = count;
        }
        unk24->SetVertexShaderConstantI(param->unk20, data, n, 0);
    }
}
