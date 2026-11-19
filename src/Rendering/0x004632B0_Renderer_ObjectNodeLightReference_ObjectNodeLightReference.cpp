// Candidate for 0x004632B0 Renderer::ObjectNodeLightReference::~ObjectNodeLightReference. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
template <class T>
class SafePointerList {
public:
    virtual ~SafePointerList();
    int pad0[5];
};
}

namespace Renderer {
class ObjectNodeLightReference : public General::SafePointerList<Renderer::ObjectNodeLightReference> {
public:
    virtual ~ObjectNodeLightReference();
    int unk18;
};

// FUNCTION: 0x004632B0
ObjectNodeLightReference::~ObjectNodeLightReference() {
    unk18 = 0;
}
}
