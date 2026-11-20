#include <vector>
namespace Animation { struct BlendTreeNode { int data[12]; BlendTreeNode(); BlendTreeNode(const BlendTreeNode&); ~BlendTreeNode(); }; }
// FUNCTION: 0x00814670 std::vector<Animation::BlendTreeNode>::push_back
template class std::vector<Animation::BlendTreeNode>;
