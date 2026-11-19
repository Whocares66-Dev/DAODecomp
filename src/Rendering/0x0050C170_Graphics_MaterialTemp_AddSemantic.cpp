namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialTemp {
public:
    char pad0[8];
    std::vector<unsigned int> semantics;
    void AddSemantic(unsigned int child);
};
}

// FUNCTION: 0x0050C170
void Graphics::MaterialTemp::AddSemantic(unsigned int child)
{
    if (child != 0) {
        semantics.push_back(child);
    }
}
