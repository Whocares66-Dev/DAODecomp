#pragma once
#include <windows.h>
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    bool EqualsNoCase(const wchar_t*);
    void Assign(const wchar_t*);
};
}
namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int);
    virtual ~MaterialBuilderTemp() {}
    virtual void* Build() = 0;
    virtual void ReadAttributes(wchar_t**) = 0;
    virtual void vf0C();
    void SetName(const std::wstring&);
};
class MaterialParamTemp : public MaterialBuilderTemp {
public:
    MaterialParamTemp();
    virtual ~MaterialParamTemp();
    virtual void* Build();
    virtual void ReadAttributes(wchar_t**);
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
    char pad0[4];
    ECBase::ECString name08;
    std::wstring name24, name40;
    int size;
    std::wstring name60, name7C;
    unsigned short stage;
    std::wstring name9C, usage;
    int unkD4;
};
}

