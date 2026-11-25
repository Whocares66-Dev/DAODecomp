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



namespace Animation {
namespace AnimationTreeBuilder {

class NodeVector : public std::vector<Node> {
public:
    NodeVector(unsigned int n);
};

// FUNCTION: 0x00817A00
NodeVector::NodeVector(unsigned int n) {
    if (n > 0)
        resize(n, Node());
}

}
}
