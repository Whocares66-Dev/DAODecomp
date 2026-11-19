// Candidate for 0x005095A0 Graphics::MaterialLogicTestTemp::SetShaderModel.

class String {
public:
    int WideToLong();
};

namespace Graphics {

class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialLogicTestTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTestTemp();
    virtual void vf10();
    virtual void Build();
    virtual void ReadAttributes();
    void SetShaderModel(const void* value);
    int unk8;
};

}

// FUNCTION: 0x005095A0
void Graphics::MaterialLogicTestTemp::SetShaderModel(const void* value)
{
    int r = ((String*)value)->WideToLong();
    if (r == 3) {
        unk8 = unk8 | 1;
        return;
    }
    if (r == 2) {
        unk8 = unk8 | 2;
        unsigned int v = unk8;
        if (v & 0x1c) {
            unk8 = v & 0xffffffe3;
        }
    }
}
