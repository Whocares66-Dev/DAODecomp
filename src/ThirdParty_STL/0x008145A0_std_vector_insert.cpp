#include <vector>
namespace Animation { struct BlendTreeNode { int d[12]; bool operator==(const BlendTreeNode& o) const { return d[0] == o.d[0]; } bool operator<(const BlendTreeNode& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x008145A0 std::vector<Animation::BlendTreeNode>::insert
template class std::vector<Animation::BlendTreeNode>;
