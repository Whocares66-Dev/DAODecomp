#pragma once

namespace Graphics {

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

}


#if !defined(DAO_DECL_GLOBAL_STRING) || defined(String) || defined(std) || defined(ECBase)
#if !defined(String) && !defined(std) && !defined(ECBase)
#define DAO_DECL_GLOBAL_STRING
#endif
class String {
public:
    int WideToLong();
    int unk0;
    wchar_t* ptr4;
    int pad8[3];
    unsigned int size;
    unsigned int res;
};
#endif


namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
#endif

}

namespace Graphics {

#if !defined(DAO_DECL_MATERIALLOGICTESTTEMP) || defined(MaterialLogicTestTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialLogicTestTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALLOGICTESTTEMP
#endif
class MaterialLogicTestTemp : public Graphics::MaterialBuilderTemp {
public:
    virtual void Build();  /* override slot 1, not yet matched, named after Graphics::MaterialEffectParamTemp::Build */
    virtual void ReadAttributes(const wchar_t** attributes);  // override slot 2, matched, 0x0050B1E0
    virtual void vf10();  /* new slot 4, not yet matched */
    MaterialLogicTestTemp() throw();
    void SetShaderModel(const void* value);
    void SetDetail(String* value);
    void SetShaderModel(const std::wstring& value);
    void SetDetail(const std::wstring& value) throw();
    int unk8;  // +0x8 own, 4 files
};
#endif

}


