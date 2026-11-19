namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialLogicBlock {
public:
    void Validate();
};
}

class MaterialLogic {
public:
    virtual ~MaterialLogic();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual Graphics::MaterialLogicBlock* v14();
};

namespace Graphics {
class MaterialSemantic {
public:
    MaterialSemantic();
    int pad[0x10];
    void SetName(const std::wstring& n);
    void SetCategories(const std::wstring& list);
    void SetTechniqueTree(MaterialLogicBlock* tree);
    void SelectTechnique();
    void Validate();
};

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
    virtual void SetName(const std::wstring& n);
    virtual void SetRenderClass(wchar_t* value);
    virtual void SetLogic(void* child);
    virtual ~MaterialSemanticTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;
    std::wstring renderClass;
    MaterialLogic* logic;
    MaterialSemantic* semantic;
};
}

// FUNCTION: 0x00508E20
void Graphics::MaterialSemanticTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    const wchar_t** base = attributes;
    if (base[i] != 0) {
        do {
            const wchar_t** p = &base[i];
            if (_wcsicmp(*p, L"Name") == 0 || _wcsicmp(*p, L"ID") == 0) {
                SetName(std::wstring(p[1]));
            } else if (_wcsicmp(*p, L"RenderClass") == 0) {
                SetRenderClass(const_cast<wchar_t*>(p[1]));
            }
            i += 2;
        } while (base[i] != 0);
    }
}
