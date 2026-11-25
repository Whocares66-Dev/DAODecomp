#include <vector>
namespace Animation {
namespace AnimationTreeBuilder {

struct Node {
    Node();
    Node(const Node& other);
    ~Node();
    int pad[0x13];
};

}
}

extern "C" void __cdecl _invalid_parameter_noinfo();


namespace Animation {
namespace AnimationTreeBuilder {

class NodeVector : public std::vector<Node> {
public:
    static Node s_default;
    void* At(unsigned int i);
};

// FUNCTION: 0x00816BA0
void* NodeVector::At(unsigned int i) {
    if (i < size())
        return &(*this)[i];
    return &s_default;
}

}
}
