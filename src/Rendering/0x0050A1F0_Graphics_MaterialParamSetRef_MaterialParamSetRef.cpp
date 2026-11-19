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
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
};

class MaterialParamSetRef : public Graphics::MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes();
};

// FUNCTION: 0x0050A1F0
MaterialParamSetRef::~MaterialParamSetRef()
{
}
}
