#include <memory>
#include <string>
#include <algorithm>
namespace Animation { namespace AnimationTreeBuilder {
struct Node {
    std::wstring name;
    std::wstring text;
    int data[5];
    Node(const Node&);
    ~Node();
};
}}
// FUNCTION: 0x00816D00 std::_Uninit_copy<Animation::AnimationTreeBuilder::Node *,Animation::AnimationTreeBuilder::Node *,std::allocator<Animation::AnimationTreeBuilder::Node>>
template Animation::AnimationTreeBuilder::Node* std::_Uninit_copy(
    Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*,
    Animation::AnimationTreeBuilder::Node*, std::allocator<Animation::AnimationTreeBuilder::Node>&,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
