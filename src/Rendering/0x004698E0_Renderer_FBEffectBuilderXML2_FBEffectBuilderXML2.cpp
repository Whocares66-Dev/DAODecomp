// Candidate for 0x004698E0 Renderer::FBEffectBuilderXML2::~FBEffectBuilderXML2. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct list {
    ~list();
};
}

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    virtual ~FBEffectBuilderXML2();
    int pad0[3];
    std::list<int> items;
};
}

// FUNCTION: 0x004698E0
Renderer::FBEffectBuilderXML2::~FBEffectBuilderXML2() {
}
