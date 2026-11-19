// Candidate for 0x004632D0 Renderer::LightList::~LightList. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
template<class T> class SafePointer {
public:
    int unk0;
};
}

namespace Renderer {
class ObjectNodeLightReference;
}

namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {
class LightList {
public:
    void* comparator;
    unsigned int capacity;
    std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> > references;
    ~LightList();
};
}

// FUNCTION: 0x004632D0
Renderer::LightList::~LightList() {
    comparator = 0;
    capacity = 0;
}
