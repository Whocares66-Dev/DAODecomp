// Candidate for 0x0046E410 Renderer::ADMaterialNameAffinity::ADMaterialNameAffinity.

namespace std {
struct wstring {
    int pad0[6];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Renderer {
class IAffinityDirective {
public:
    virtual ~IAffinityDirective() {}
};

class ADMaterialNameAffinity : public IAffinityDirective {
public:
    std::wstring name;
    ADMaterialNameAffinity(const wchar_t* name);
    virtual ~ADMaterialNameAffinity();
};
}

// FUNCTION: 0x0046E410
Renderer::ADMaterialNameAffinity::ADMaterialNameAffinity(const wchar_t* n)
{
    reinterpret_cast<ECBase::ECString*>(&name)->Assign(n);
}
