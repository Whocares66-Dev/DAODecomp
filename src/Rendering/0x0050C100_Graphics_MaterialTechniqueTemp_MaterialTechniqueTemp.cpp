namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    ~vector();
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
    unsigned int kind;
};

class MaterialTechniqueTemp : public MaterialBuilderTemp {
public:
    MaterialTechniqueTemp();
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const wchar_t* name);
    virtual void AddPass(unsigned int child);
    virtual ~MaterialTechniqueTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;                 // 0x08
    std::vector<unsigned int> passes;  // 0x24
    int unk34;                         // 0x34
};
}

// FUNCTION: 0x0050C100
Graphics::MaterialTechniqueTemp::MaterialTechniqueTemp() : MaterialBuilderTemp(8), passes(0)
{
    unk34 = 0;
}
