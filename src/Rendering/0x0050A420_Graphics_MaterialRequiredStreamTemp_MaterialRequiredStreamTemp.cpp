namespace std {
class wstring {
public:
    ~wstring();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
};

class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    virtual void vf10();
    virtual void SetName();
    virtual ~MaterialRequiredStreamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
}

// FUNCTION: 0x0050A420
Graphics::MaterialRequiredStreamTemp::~MaterialRequiredStreamTemp()
{
}
