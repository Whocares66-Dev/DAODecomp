// Candidate for 0x0046E480 Renderer::ADMaterialNameAffinity::~ADMaterialNameAffinity.

namespace std {
struct wstring {
    int pad0[6];
    ~wstring();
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
    virtual ~ADMaterialNameAffinity();
};
}

// FUNCTION: 0x0046E480
Renderer::ADMaterialNameAffinity::~ADMaterialNameAffinity() {}
