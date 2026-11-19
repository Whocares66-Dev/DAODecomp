#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialSemantic {
public:
    static int NameToId(const std::wstring& name);
};
}

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective();
    virtual bool Matches(void* node) = 0;
    virtual void vf08() = 0;
    virtual void Merge();
    virtual int GetKind() = 0;
};

class ADSemanticNameAffinity : public IAffinityDirective {
public:
    int unk4;
    ADSemanticNameAffinity(const wchar_t* name);
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual int GetKind();
};
}

// FUNCTION: 0x0046E500
Renderer::ADSemanticNameAffinity::ADSemanticNameAffinity(const wchar_t* name) {
    std::wstring local(name);
    unk4 = Graphics::MaterialSemantic::NameToId(local);
}
