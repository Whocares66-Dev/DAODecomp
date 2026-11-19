namespace std {
template<class T>
struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

struct Binding { char pad[0x20]; int slot; };

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x78];
    std::vector<unsigned> field78;
    std::vector<unsigned> field88;
    __forceinline std::vector<unsigned>* Pick(Binding* b) {
        return b->slot < 0x20 ? &field88 : &field78;
    }
    void AddBinding(Binding* binding);
};
}

// FUNCTION: 0x00504DA0
void Graphics::MaterialPass::AddBinding(Binding* binding)
{
    Pick(binding)->push_back((unsigned&)binding);
}
