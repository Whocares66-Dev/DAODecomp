namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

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

class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    MaterialEffectParamTemp();
    virtual void vf10();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes();
    void vf0C();
    std::wstring unk08;
    std::wstring unk24;
    std::wstring unk40;
    std::wstring effectID;
    std::wstring unk78;
    unsigned short unk94;
    unsigned short pad96;
    std::wstring unk98;
    int unkB4;
    int unkB8;
    int unkBC;
};
}

// FUNCTION: 0x00509DD0
Graphics::MaterialEffectParamTemp::MaterialEffectParamTemp() : MaterialBuilderTemp(0x800) {
    unk94 = 0xffff;
    unkB4 = 0;
    unkB8 = 0x13;
    unkBC = 0;
}
