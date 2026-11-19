namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class MaterialLogic {
public:
    virtual ~MaterialLogic();
};

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialSemanticTemp : public MaterialBuilderTemp {
public:
    MaterialSemanticTemp();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetName();
    virtual void SetRenderClass();
    virtual void SetLogic(void* child);
    virtual ~MaterialSemanticTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;
    std::wstring renderClass;
    MaterialLogic* logic;
    int unk44;
};
}

// FUNCTION: 0x005096E0
Graphics::MaterialSemanticTemp::~MaterialSemanticTemp()
{
    if (logic) {
        delete logic;
    }
}
