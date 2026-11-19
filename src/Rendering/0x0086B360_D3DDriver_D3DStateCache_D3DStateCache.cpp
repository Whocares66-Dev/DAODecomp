// Candidate for 0x0086B360 D3DDriver::D3DStateCache::~D3DStateCache. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace D3DDriver {
class D3DStateCache {
public:
    int pad0[0x61b4 / 4];
    std::vector<void*> textureList;
    ~D3DStateCache();
};
}

// FUNCTION: 0x0086B360
D3DDriver::D3DStateCache::~D3DStateCache() {
}
