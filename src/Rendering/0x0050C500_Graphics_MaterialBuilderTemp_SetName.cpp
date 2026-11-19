// Candidate for 0x0050C500 Graphics::MaterialBuilderTemp::SetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    void operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
    std::wstring name;
    void SetName(const std::wstring& name);
};
}

// FUNCTION: 0x0050C500
void Graphics::MaterialBuilderTemp::SetName(const std::wstring& name)
{
    this->name = name;
}
