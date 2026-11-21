class Core {
public:
    template<class T> __declspec(noalias) void GetVectorRange(T** outBegin, T** outEnd);
};

namespace Graphics {

class ShaderParameter {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void ApplyParameters(void* vs, void* ps, void* block, void* driver);
};

bool ProvideShaderParameter(void* param, void* context, void* block);
void* __cdecl GetCurrentDriver();

class MaterialPass {
public:
    char pad0[0xb8];
    Core field_B8;
    char padBC[0x0f];
    Core field_C8;
    void* GetVertexShaderHandle();
    void* GetPixelShaderHandle();
    void ApplyParameters(void* context, void* block);
};

}

// FUNCTION: 0x005049B0
void Graphics::MaterialPass::ApplyParameters(void* context, void* block)
{
    void* vs;
    void* ps;
    void* driver;
    void** begin;
    void** end;
    field_B8.GetVectorRange(&begin, &end);
    vs = GetVertexShaderHandle();
    ps = GetPixelShaderHandle();
    driver = GetCurrentDriver();
    void** cur = begin;
    if (cur < end) {
        do {
            ShaderParameter* param = (ShaderParameter*)*cur;
            if (ProvideShaderParameter(param, context, block)) {
                param->ApplyParameters(vs, ps, block, driver);
            }
            ++cur;
        } while (cur < end);
        begin = cur;
    }
    field_C8.GetVectorRange(&begin, &end);
    void** e = end;
    for (void** p = begin; p < e; p = p + 1) {
        ProvideShaderParameter(*p, context, block);
    }
}


