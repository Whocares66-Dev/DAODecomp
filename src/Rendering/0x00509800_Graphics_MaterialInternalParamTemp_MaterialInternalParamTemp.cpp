namespace std {
struct wstring {
    int data[4];
    ~wstring();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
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
    int pad2[4];                 // 0x34..0x43
    std::wstring samplerName;    // 0x44
    virtual void GetParam();
    virtual ~MaterialInternalParamTemp();
    virtual void Build();
    virtual void ReadAttributes();
};
}

// FUNCTION: 0x00509800
Graphics::MaterialInternalParamTemp::~MaterialInternalParamTemp()
{
}
