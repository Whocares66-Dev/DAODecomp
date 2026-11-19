namespace std {
struct wstring {
    int data[4];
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
};

class MaterialInternalParamTemp : public MaterialBuilderTemp {
public:
    int pad0[1];                 // 0x04..0x07
    std::wstring a;              // 0x08
    int pad1[3];                 // 0x18..0x23
    std::wstring b;              // 0x24
    int pad2[3];                 // 0x34..0x3F
    unsigned short stage;        // 0x40
    unsigned short pad2b;        // 0x42
    std::wstring samplerName;    // 0x44
    int pad3[3];                 // 0x54..0x5F
    int unk60;                   // 0x60
    MaterialInternalParamTemp();
    virtual void GetParam();
    virtual ~MaterialInternalParamTemp();
    virtual void Build();
    virtual void ReadAttributes();
};
}

// FUNCTION: 0x00509770
Graphics::MaterialInternalParamTemp::MaterialInternalParamTemp() : MaterialBuilderTemp(0x40)
{
    stage = 0xffff;
    unk60 = 0;
}
