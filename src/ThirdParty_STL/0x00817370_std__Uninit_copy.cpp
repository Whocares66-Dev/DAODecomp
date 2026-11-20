#include <vector>
#include <string>
namespace Animation { namespace AnimationTreeBuilder {
struct Node {
    std::wstring name, text;
    float unk38;
    int unk3C, unk40, unk44, unk48;
    Node();
    Node(const Node&);
    ~Node();
};
} }
// FUNCTION: 0x00817370 std::vector<Animation::AnimationTreeBuilder::Node>::_Ucopy
template class std::vector<Animation::AnimationTreeBuilder::Node>;
