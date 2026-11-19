// Candidate for 0x004FCCA0 Graphics::MaterialPixelShader::IsValid.

namespace Graphics {

class ShaderParameterSet {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual bool IsValid();
};

class MaterialPixelShader {
public:
    bool IsValid();
private:
    int pad0[0xA];
    bool unk28;
    char pad29[0xB];
    ShaderParameterSet* unk34;
    unsigned int unk38;
};

}

// FUNCTION: 0x004FCCA0
bool Graphics::MaterialPixelShader::IsValid()
{
    if (unk34 == 0 || !unk34->IsValid())
        unk28 = false;
    return unk28;
}
