// Candidate for 0x0050C3D0 Graphics::MaterialTechniqueTemp::AddPass. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialTechniqueTemp {
public:
    int pad0[9];                       // 0x00..0x23
    std::vector<unsigned int> passes;  // 0x24
    void AddPass(unsigned int child);
};
}

// FUNCTION: 0x0050C3D0
void Graphics::MaterialTechniqueTemp::AddPass(unsigned int child)
{
    passes.push_back(child);
}
