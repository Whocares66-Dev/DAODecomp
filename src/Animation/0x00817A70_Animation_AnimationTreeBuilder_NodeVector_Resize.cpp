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

namespace std {
template <class T>
struct vector {
    void resize(unsigned int n, T v);
};
}

namespace Animation {
namespace AnimationTreeBuilder {

class NodeVector : public std::vector<Node> {
public:
    void Resize(unsigned int n);
};

// FUNCTION: 0x00817A70
void NodeVector::Resize(unsigned int n) {
    resize(n, Node());
}

}
}
