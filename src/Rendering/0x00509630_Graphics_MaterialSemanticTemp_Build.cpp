namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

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
    virtual void SetName();
    virtual void SetRenderClass();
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

// FUNCTION: 0x00509630
void Graphics::MaterialSemanticTemp::Build()
{
    semantic = new MaterialSemantic();
    semantic->SetName(name);
    semantic->SetCategories(renderClass);
    if (logic) {
        MaterialLogicBlock* tree = logic->v14();
        tree->Validate();
        semantic->SetTechniqueTree(tree);
    }
    semantic->SelectTechnique();
    semantic->Validate();
}
