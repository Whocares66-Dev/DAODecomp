namespace std {
class wstring {
public:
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
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
};

class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    MaterialRequiredStreamTemp();
    virtual void vf10();
    virtual void SetName();
    virtual ~MaterialRequiredStreamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
}

// FUNCTION: 0x0050A3C0
Graphics::MaterialRequiredStreamTemp::MaterialRequiredStreamTemp() : MaterialBuilderTemp(0x80)
{
}
