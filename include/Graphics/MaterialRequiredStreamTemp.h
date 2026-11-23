#pragma once

namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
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



#if !defined(DAO_DECL_MATERIALREQUIREDSTREAMTEMP) || defined(MaterialRequiredStreamTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialRequiredStreamTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALREQUIREDSTREAMTEMP
#endif
class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:

    std::wstring name;
    MaterialRequiredStreamTemp();
    virtual void vf10();
    virtual void SetName(const std::wstring& s);
    virtual ~MaterialRequiredStreamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
#endif

}
