// Candidate for 0x00464A30 Renderer::LightList::LightList. Check: python tools/daocheck.py <this file>

namespace General {
template<class T> struct SafePointer {
    T* ptr;
};
}

namespace Renderer {
struct ObjectNodeLightReference;
}

namespace std {
template<class T> struct vector {
    vector(int a);
};
}

namespace Renderer {
class LightList {
public:
    void* comparator;
    unsigned int capacity;
    std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> > references;
    LightList();
};
}

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0) {
}
