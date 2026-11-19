namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    ~vector();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    int unk04;
};

class MaterialLogicTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTemp();
    virtual void ReadAttributes();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void SetName();
    virtual void SetTechnique(void* child);
    virtual void AddPass();
    virtual void AddTestFlags(unsigned int flags);
    virtual ~MaterialLogicTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;
    std::vector<unsigned int> data;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
};
}

// FUNCTION: 0x0050C070
Graphics::MaterialLogicTemp::MaterialLogicTemp()
    : Graphics::MaterialBuilderTemp(4)
{
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
}
