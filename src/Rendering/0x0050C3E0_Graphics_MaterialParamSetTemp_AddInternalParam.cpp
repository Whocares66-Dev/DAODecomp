// Candidate for 0x0050C3E0 Graphics::MaterialParamSetTemp::AddInternalParam. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialParamSetTemp {
public:
    int pad0[0x34 / 4];
    std::vector<unsigned int> params;
    void AddInternalParam(unsigned int child);
};
}

// FUNCTION: 0x0050C3E0
void Graphics::MaterialParamSetTemp::AddInternalParam(unsigned int child)
{
    params.push_back(child);
}
