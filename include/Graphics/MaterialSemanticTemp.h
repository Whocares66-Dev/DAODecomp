#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}
namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* value);
};
}
namespace Graphics {
class MaterialLogicBlock { public: void Validate(); };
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

