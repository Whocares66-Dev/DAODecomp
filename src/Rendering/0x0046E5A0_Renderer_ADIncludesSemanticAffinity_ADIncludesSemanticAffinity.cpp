namespace std {
struct wstring {
    wchar_t buf[8];
    int size;
    int res;
    int extra;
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
    virtual void Merge(void* other);
    virtual int GetKind();
};

class ADIncludesSemanticAffinity : public IAffinityDirective {
public:
    virtual bool Matches(void* node);
    virtual void vf08();
    virtual int GetKind();
    int affinity;
    int cachedSlot;
    bool cachedResult;
    ADIncludesSemanticAffinity(const wchar_t* name);
};
}

// FUNCTION: 0x0046E5A0
Renderer::ADIncludesSemanticAffinity::ADIncludesSemanticAffinity(const wchar_t* name)
    : cachedSlot(-1)
    , cachedResult(false)
{
    std::wstring s(name);
    affinity = Graphics::MaterialSemantic::NameToId(s);
}
