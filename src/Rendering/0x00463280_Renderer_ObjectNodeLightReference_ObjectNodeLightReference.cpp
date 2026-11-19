// Candidate for 0x00463280 Renderer::ObjectNodeLightReference::ObjectNodeLightReference.

namespace std {
template <class T>
struct vector {
    vector(unsigned int n);
    int pad[4];
};
}

namespace General {
template <class T>
class SafePointerList {
public:
    SafePointerList() : list(0) { pad14 = 0; }
    virtual ~SafePointerList();
    std::vector<unsigned int> list;
    int pad14;
};
}

namespace Renderer {
class ObjectNodeLightReference : public General::SafePointerList<Renderer::ObjectNodeLightReference> {
public:
    ObjectNodeLightReference(int p);
    virtual ~ObjectNodeLightReference();
    int unk18;
};

// FUNCTION: 0x00463280
ObjectNodeLightReference::ObjectNodeLightReference(int p) {
    unk18 = p;
}
}
