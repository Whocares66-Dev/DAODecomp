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
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
};

class MaterialParamSetRef : public Graphics::MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes();
};

// FUNCTION: 0x0050A190
MaterialParamSetRef::MaterialParamSetRef() : MaterialBuilderTemp(0x2000)
{
}
}
