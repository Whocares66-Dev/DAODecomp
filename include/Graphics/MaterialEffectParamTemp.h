#pragma once
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
#endif

}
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


#if !defined(DAO_DECL_MATERIALEFFECTPARAMTEMP) || defined(MaterialEffectParamTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialEffectParamTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALEFFECTPARAMTEMP
#endif
class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    MaterialEffectParamTemp();
    virtual void vf10();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    unsigned GetKind();
    void SetEffectID(const std::wstring& value);
    void SetResourceID(const std::wstring& value);
    void SetStage(void* value);
    void SetStage(const std::wstring& value);
    void SetSamplerName(const std::wstring& value);
    std::wstring unk08;
    std::wstring unk24;
    std::wstring unk40;
    std::wstring effectID;
    std::wstring unk78;
    unsigned short unk94;
    unsigned short pad96;
    std::wstring samplerName;
    int unkB4;
    int unkB8;
    int unkBC;
};
#endif

}
