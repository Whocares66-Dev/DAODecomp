#pragma once
#include <windows.h>
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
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
    bool EqualsNoCase(const wchar_t*);
    void Assign(const wchar_t*);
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
    MaterialBuilderTemp(unsigned int);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t**) = 0;
    virtual unsigned GetKind();
    void SetName(const std::wstring&);

 int unk4;
};
#endif


#if !defined(DAO_DECL_MATERIALPARAMTEMP) || defined(MaterialParamTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialParamTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMTEMP
#endif
class MaterialParamTemp : public MaterialBuilderTemp {
public:
    MaterialParamTemp();
    virtual ~MaterialParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t**);
    virtual int GetParam();
    void SetStage(const void*);
    void SetSize(const void*);
    void SetStage(const std::wstring&);
    void SetSize(const std::wstring&);
    void SetSamplerName(const std::wstring&);
    void SetUsage(const std::wstring&);
    void SetMin(const std::wstring&);
    void SetMax(const std::wstring&);
    void* CreateArt();

    ECBase::ECString name08;
    std::wstring name24, name40;
    int size;
    std::wstring name60, name7C;
    unsigned short stage;
    std::wstring name9C, usage;
    int unkD4;
};
#endif

}

