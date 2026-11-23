#pragma once
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
#endif

}
namespace ECBase {

#if !defined(DAO_DECL_ECSTRING) || defined(ECString) || defined(std) || defined(ECBase)
#if !defined(ECString) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECSTRING
#endif
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* value);
    bool EqualsNoCase(const wchar_t*);
};
#endif

}
namespace Graphics {

#if !defined(DAO_DECL_MATERIALLOGICBLOCK) || defined(MaterialLogicBlock) || defined(std) || defined(ECBase)
#if !defined(MaterialLogicBlock) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALLOGICBLOCK
#endif
class MaterialLogicBlock { public: void Validate(); };
#endif

}

#if !defined(DAO_DECL_MATERIALLOGIC) || defined(MaterialLogic) || defined(std) || defined(ECBase)
#if !defined(MaterialLogic) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALLOGIC
#endif
class MaterialLogic {
public:
    virtual ~MaterialLogic();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual Graphics::MaterialLogicBlock* v14();
};
#endif

namespace Graphics {

#if !defined(DAO_DECL_MATERIALSEMANTIC) || defined(MaterialSemantic) || defined(std) || defined(ECBase)
#if !defined(MaterialSemantic) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALSEMANTIC
#endif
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
#endif


#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual unsigned GetKind();
    int unk4;
};
#endif


#if !defined(DAO_DECL_MATERIALSEMANTICTEMP) || defined(MaterialSemanticTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialSemanticTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALSEMANTICTEMP
#endif
class MaterialSemanticTemp : public MaterialBuilderTemp {
public:
    MaterialSemanticTemp();
    virtual void vf10();
    virtual void vf14();
    virtual MaterialSemantic* vf18();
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
#endif

}

