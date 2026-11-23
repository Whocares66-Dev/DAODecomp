#pragma once

namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
class wstring {
public:
    wstring();
    ~wstring();
    char storage[28];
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
    virtual void vf0C();

 int unk4;
};
#endif



#if !defined(DAO_DECL_MATERIALPARAMSETREF) || defined(MaterialParamSetRef) || defined(std) || defined(ECBase)
#if !defined(MaterialParamSetRef) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMSETREF
#endif
class MaterialParamSetRef : public MaterialBuilderTemp {
public:

    std::wstring name;
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
#endif

}

