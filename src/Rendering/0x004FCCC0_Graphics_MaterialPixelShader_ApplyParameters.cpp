// Candidate for 0x004FCCC0 Graphics::MaterialPixelShader::ApplyParameters.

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
    virtual void vf9();
    virtual void vf10();
    virtual void ApplyParameters(void* visitor);
};

class MaterialPixelShader {
public:
    bool Bind();
    void ApplyParameters(void* visitor);
private:
    char pad0[0x18];
    unsigned int unk18;
    int pad1C[5];
    int* unk30;
    ShaderParameterSet* unk34;
    unsigned int unk38;
};

}

// FUNCTION: 0x004FCCC0
void Graphics::MaterialPixelShader::ApplyParameters(void* visitor)
{
    if (unk34 != 0) {
        unk34->ApplyParameters(visitor);
    }
}
