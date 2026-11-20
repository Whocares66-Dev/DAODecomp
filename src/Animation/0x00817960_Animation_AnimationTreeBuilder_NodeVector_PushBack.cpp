#include <vector>
namespace Animation { namespace AnimationTreeBuilder {
struct Node { Node(); Node(const Node&); ~Node(); int pad[0x13]; };
class NodeVector : public std::vector<Node> { public: void PushBack(const Node& node); };
// FUNCTION: 0x00817960
void NodeVector::PushBack(const Node& node) {
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, node);
    else
        insert(end(), node);
}
} }
