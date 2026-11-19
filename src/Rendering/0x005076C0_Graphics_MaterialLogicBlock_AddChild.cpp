namespace std {
template<class T>
struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

namespace Graphics {
class MaterialLogicBlock {
public:
    int unk0;
    std::vector<unsigned int> items;  // at +4
    void AddChild(unsigned int child);
};
}

// FUNCTION: 0x005076C0
void Graphics::MaterialLogicBlock::AddChild(unsigned int child)
{
    if (child != 0) {
        items.push_back(child);
    }
}
