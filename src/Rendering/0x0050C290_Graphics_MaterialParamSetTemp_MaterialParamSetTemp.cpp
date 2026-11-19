namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int pad0[1];
};

class MaterialParamSetTemp : public MaterialBuilderTemp {
public:
    MaterialParamSetTemp();
    virtual ~MaterialParamSetTemp();
    virtual void Build();
    virtual void ReadAttributes();
    std::wstring name;
    std::vector<unsigned int> unk24;
    std::vector<unsigned int> params;
};
}

// FUNCTION: 0x0050C290
Graphics::MaterialParamSetTemp::MaterialParamSetTemp() : MaterialBuilderTemp(0x1000)
{
}
