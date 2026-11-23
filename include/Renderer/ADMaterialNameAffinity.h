#pragma once
// The factory renames the base and supplies its destructor in that translation unit.
#pragma push_macro("IAffinityDirective")
#ifdef IAffinityDirective
#undef IAffinityDirective
#include "Renderer/IAffinityDirective.h"
#else
#include "Renderer/IAffinityDirective.h"
namespace Renderer {
inline IAffinityDirective::~IAffinityDirective() {}
}
#endif
namespace std {
struct wstring {
    int pad0[6];
    wstring();
    ~wstring();
};
}
namespace Renderer {
class ADMaterialNameAffinity : public IAffinityDirective {
public:
    virtual ~ADMaterialNameAffinity();
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual void Merge(void* other);
    virtual int GetKind();
    ADMaterialNameAffinity(const wchar_t* name);
    std::wstring name;
    char pad1c[4];
};
}
#pragma pop_macro("IAffinityDirective")
