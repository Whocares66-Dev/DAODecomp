#pragma once
namespace std {
struct wstring {
    int pad0[6];
    wstring();
    ~wstring();
};
}
namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective() {}
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void vf0c();
    virtual void GetKind();
};
class ADMaterialNameAffinity : public IAffinityDirective {
public:
    virtual ~ADMaterialNameAffinity();
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void vf0c();
    virtual void GetKind();
    ADMaterialNameAffinity(const wchar_t* name);
    std::wstring name;
    char pad1c[4];
};
}
